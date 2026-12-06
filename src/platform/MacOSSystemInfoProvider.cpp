
#include "MacOSSystemInfoProvider.h"

#include <cstdint>
#include <algorithm>

#include <mach/mach.h>
#include <mach/host_info.h>
#include <mach/processor_info.h>

#include <sys/sysctl.h>
#include <sys/mount.h>
#include <sys/statvfs.h>

#include <ifaddrs.h>
#include <net/if.h>
#include <utility>

SystemStats MacOSSystemInfoProvider::getSystemStats()
{
    SystemStats stats;

    const auto now = std::chrono::steady_clock::now();

    // -------------------------------------------------
    // 1. CPU AND PER CORE UTILIZATION
    // -------------------------------------------------

    natural_t cpuCount = 0;
    processor_info_array_t cpuInfo = nullptr;
    mach_msg_type_number_t cpuInfoCount = 0;

    kern_return_t cpuResult = host_processor_info(
        mach_host_self(),
        PROCESSOR_CPU_LOAD_INFO,
        &cpuCount,
        &cpuInfo,
        &cpuInfoCount
    );

    if (cpuResult == KERN_SUCCESS)
    {
        unsigned long long totalTicks = 0;
        unsigned long long userTicks = 0;
        unsigned long long systemTicks = 0;
        unsigned long long idleTicks = 0;

        std::vector<unsigned long long> currentCoreTotal;
        std::vector<unsigned long long> currentCoreIdle;

        stats.perCoreUsage.resize(cpuCount, 0.0);

        for (natural_t i = 0; i < cpuCount; i++)
        {
            integer_t *cpuData = cpuInfo + (i * CPU_STATE_MAX);

            unsigned long long coreUser =
                cpuData[CPU_STATE_USER] + cpuData[CPU_STATE_NICE];

            unsigned long long coreSystem =
                cpuData[CPU_STATE_SYSTEM];

            unsigned long long coreIdle =
                cpuData[CPU_STATE_IDLE];

            unsigned long long coreTotal =
                coreUser + coreSystem + coreIdle;

            userTicks += coreUser;
            systemTicks += coreSystem;
            idleTicks += coreIdle;
            totalTicks += coreTotal;

            currentCoreTotal.push_back(coreTotal);
            currentCoreIdle.push_back(coreIdle);

            if (!firstCpuReading &&
                i < previousCoreTotalTicks.size() &&
                i < previousCoreIdleTicks.size())
            {
                unsigned long long totalDifference =
                    coreTotal - previousCoreTotalTicks[i];

                unsigned long long idleDifference =
                    coreIdle - previousCoreIdleTicks[i];

                if (totalDifference > 0)
                {
                    stats.perCoreUsage[i] =
                        100.0 * (totalDifference - idleDifference)
                        / totalDifference;
                }
            }
        }

        if (!firstCpuReading && totalTicks >= previousTotalTicks)
        {
            unsigned long long totalDifference =
                totalTicks - previousTotalTicks;

            unsigned long long userDifference =
                userTicks - previousUserTicks;

            unsigned long long systemDifference =
                systemTicks - previousSystemTicks;

            unsigned long long idleDifference =
                idleTicks - previousIdleTicks;

            if (totalDifference > 0)
            {
                stats.cpuUsage =
                    100.0 * (totalDifference - idleDifference)
                    / totalDifference;

                stats.userCpuUsage =
                    100.0 * userDifference / totalDifference;

                stats.systemCpuUsage =
                    100.0 * systemDifference / totalDifference;

                stats.idleCpuUsage =
                    100.0 * idleDifference / totalDifference;
            }
        }

        previousTotalTicks = totalTicks;
        previousUserTicks = userTicks;
        previousSystemTicks = systemTicks;
        previousIdleTicks = idleTicks;

        previousCoreTotalTicks = std::move(currentCoreTotal);
        previousCoreIdleTicks = std::move(currentCoreIdle);

        firstCpuReading = false;

        vm_deallocate(
            mach_task_self(),
            reinterpret_cast<vm_address_t>(cpuInfo),
            cpuInfoCount * sizeof(integer_t)
        );
    }

    // -------------------------------------------------
    // 2. MEMORY
    // -------------------------------------------------

    std::uint64_t totalMemory = 0;
    size_t memorySize = sizeof(totalMemory);

    if (sysctlbyname(
            "hw.memsize",
            &totalMemory,
            &memorySize,
            nullptr,
            0) == 0)
    {
        stats.totalMemoryGB =
            static_cast<double>(totalMemory)
            / (1024.0 * 1024.0 * 1024.0);
    }

    vm_statistics64_data_t vmStats {};
    mach_msg_type_number_t vmCount = HOST_VM_INFO64_COUNT;

    if (host_statistics64(
            mach_host_self(),
            HOST_VM_INFO64,
            reinterpret_cast<host_info64_t>(&vmStats),
            &vmCount) == KERN_SUCCESS)
    {
        vm_size_t pageSize = 0;
        host_page_size(mach_host_self(), &pageSize);

        std::uint64_t usedPages =
            static_cast<std::uint64_t>(vmStats.active_count) +
            vmStats.wire_count +
            vmStats.compressor_page_count;

        std::uint64_t usedMemory = usedPages * pageSize;

        std::uint64_t compressedMemory =
            static_cast<std::uint64_t>(
                vmStats.compressor_page_count
            ) * pageSize;

        stats.usedMemoryGB =
            static_cast<double>(usedMemory)
            / (1024.0 * 1024.0 * 1024.0);

        stats.compressedMemoryGB =
            static_cast<double>(compressedMemory)
            / (1024.0 * 1024.0 * 1024.0);

        stats.freeMemoryGB = std::max(
            0.0,
            stats.totalMemoryGB - stats.usedMemoryGB
        );

        if (stats.totalMemoryGB > 0)
        {
            stats.memoryUsage =
                stats.usedMemoryGB / stats.totalMemoryGB * 100.0;
        }

        std::uint64_t currentPageFaults = vmStats.faults;

        if (hasPreviousMemorySample)
        {
            double elapsed =
                std::chrono::duration<double>(
                    now - previousMemorySampleTime
                ).count();

            if (elapsed > 0 &&
                currentPageFaults >= previousPageFaults)
            {
                stats.pageFaultsPerSecond =
                    (currentPageFaults - previousPageFaults)
                    / elapsed;
            }
        }

        previousPageFaults = currentPageFaults;
        previousMemorySampleTime = now;
        hasPreviousMemorySample = true;
    }

    // -------------------------------------------------
    // 3. DISK CAPACITY
    // -------------------------------------------------

    struct statvfs diskInfo {};

    if (statvfs("/", &diskInfo) == 0)
    {
        std::uint64_t totalDisk =
            static_cast<std::uint64_t>(diskInfo.f_blocks)
            * diskInfo.f_frsize;

        std::uint64_t freeDisk =
            static_cast<std::uint64_t>(diskInfo.f_bavail)
            * diskInfo.f_frsize;

        std::uint64_t usedDisk = totalDisk - freeDisk;

        stats.totalDiskGB =
            static_cast<double>(totalDisk)
            / (1024.0 * 1024.0 * 1024.0);

        stats.usedDiskGB =
            static_cast<double>(usedDisk)
            / (1024.0 * 1024.0 * 1024.0);

        if (stats.totalDiskGB > 0)
        {
            stats.diskUsage =
                stats.usedDiskGB / stats.totalDiskGB * 100.0;
        }
    }

    // -------------------------------------------------
    // 4. NETWORK INTERFACE STATISTICS
    // -------------------------------------------------

    struct ifaddrs *interfaces = nullptr;

    std::uint64_t receivedBytes = 0;
    std::uint64_t sentBytes = 0;

    std::uint64_t receivedPackets = 0;
    std::uint64_t sentPackets = 0;

    std::uint64_t receiveErrors = 0;
    std::uint64_t transmitErrors = 0;
    std::uint64_t droppedPackets = 0;

    if (getifaddrs(&interfaces) == 0)
    {
        for (struct ifaddrs *interface = interfaces;
             interface != nullptr;
             interface = interface->ifa_next)
        {
            if (!interface->ifa_data ||
                !interface->ifa_name ||
                (interface->ifa_flags & IFF_LOOPBACK))
            {
                continue;
            }

            struct if_data *data =
                static_cast<struct if_data *>(interface->ifa_data);

            receivedBytes += data->ifi_ibytes;
            sentBytes += data->ifi_obytes;

            receivedPackets += data->ifi_ipackets;
            sentPackets += data->ifi_opackets;

            receiveErrors += data->ifi_ierrors;
            transmitErrors += data->ifi_oerrors;
            droppedPackets += data->ifi_iqdrops;
        }

        freeifaddrs(interfaces);
    }

    stats.bytesReceived = receivedBytes;
    stats.bytesSent = sentBytes;

    stats.packetsReceived = receivedPackets;
    stats.packetsSent = sentPackets;

    stats.receiveErrors = receiveErrors;
    stats.transmitErrors = transmitErrors;
    stats.droppedPackets = droppedPackets;

    if (hasPreviousNetworkSample)
    {
        double elapsed =
            std::chrono::duration<double>(
                now - previousNetworkSampleTime
            ).count();

        if (elapsed > 0 &&
            receivedBytes >= previousBytesReceived &&
            sentBytes >= previousBytesSent)
        {
            stats.downloadSpeedMBps =
                static_cast<double>(
                    receivedBytes - previousBytesReceived
                ) / elapsed / (1024.0 * 1024.0);

            stats.uploadSpeedMBps =
                static_cast<double>(
                    sentBytes - previousBytesSent
                ) / elapsed / (1024.0 * 1024.0);
        }
    }

    previousBytesReceived = receivedBytes;
    previousBytesSent = sentBytes;
    previousNetworkSampleTime = now;
    hasPreviousNetworkSample = true;

    return stats;
}
