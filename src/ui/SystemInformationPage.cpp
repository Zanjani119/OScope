
#include "SystemInformationPage.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QStorageInfo>
#include <QSysInfo>
#include <QFile>
#include <QRegularExpression>
#include <QThread>

#include <set>
#include <utility>

#ifdef Q_OS_MACOS
#include <sys/types.h>
#include <sys/sysctl.h>
#endif

#ifdef Q_OS_WIN
#include <windows.h>
#include <winreg.h>
#endif

#ifdef Q_OS_LINUX
#include <unistd.h>
#endif

namespace
{
    QFrame *createInfoCard(
        const QString &title,
        QGridLayout **infoLayout)
    {
        QFrame *card = new QFrame;
        card->setObjectName("infoCard");

        QVBoxLayout *layout = new QVBoxLayout(card);
        layout->setContentsMargins(20, 18, 20, 20);
        layout->setSpacing(14);

        QLabel *heading = new QLabel(title);
        heading->setObjectName("sectionTitle");

        layout->addWidget(heading);

        *infoLayout = new QGridLayout;
        (*infoLayout)->setHorizontalSpacing(24);
        (*infoLayout)->setVerticalSpacing(12);

        layout->addLayout(*infoLayout);
        layout->addStretch();

        return card;
    }

    void addInfoRow(
        QGridLayout *layout,
        int row,
        const QString &label,
        const QString &value)
    {
        QLabel *name = new QLabel(label);
        name->setObjectName("mutedText");

        QLabel *valueLabel = new QLabel(
            value.isEmpty() ? "Not available" : value
        );

        valueLabel->setObjectName("infoValue");
        valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
        valueLabel->setWordWrap(true);

        layout->addWidget(name, row, 0);
        layout->addWidget(valueLabel, row, 1);
    }

#ifdef Q_OS_WIN
    QString readWindowsRegistryValue(
        const wchar_t *subKey,
        const wchar_t *valueName)
    {
        HKEY key;

        if (RegOpenKeyExW(
                HKEY_LOCAL_MACHINE,
                subKey,
                0,
                KEY_READ | KEY_WOW64_64KEY,
                &key) != ERROR_SUCCESS)
        {
            return {};
        }

        wchar_t buffer[512] = {};
        DWORD bufferSize = sizeof(buffer);
        DWORD type = 0;

        LONG result = RegQueryValueExW(
            key,
            valueName,
            nullptr,
            &type,
            reinterpret_cast<LPBYTE>(buffer),
            &bufferSize
        );

        RegCloseKey(key);

        if (result != ERROR_SUCCESS || type != REG_SZ)
            return {};

        return QString::fromWCharArray(buffer);
    }
#endif
}

SystemInformationPage::SystemInformationPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    QScrollArea *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *content = new QWidget;
    content->setObjectName("scrollContent");

    QGridLayout *grid = new QGridLayout(content);
    grid->setContentsMargins(0, 0, 10, 0);
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(14);

    // Hardware
    QGridLayout *hardwareLayout = nullptr;
    QFrame *hardwareCard = createInfoCard("Hardware", &hardwareLayout);

    addInfoRow(hardwareLayout, 0, "Model", getHardwareModel());
    addInfoRow(hardwareLayout, 1, "Processor", getProcessorName());
    addInfoRow(hardwareLayout, 2, "Physical CPU cores", getPhysicalCoreCount());
    addInfoRow(hardwareLayout, 3, "Logical CPU cores", getLogicalCoreCount());
    addInfoRow(hardwareLayout, 4, "Installed memory", getInstalledMemory());

    // Operating System
    QGridLayout *osLayout = nullptr;
    QFrame *osCard = createInfoCard("Operating System", &osLayout);

    addInfoRow(osLayout, 0, "Operating system", QSysInfo::prettyProductName());
    addInfoRow(osLayout, 1, "OS version", QSysInfo::productVersion());
    addInfoRow(osLayout, 2, "Kernel", QSysInfo::kernelType());
    addInfoRow(osLayout, 3, "Kernel version", QSysInfo::kernelVersion());
    addInfoRow(osLayout, 4, "Architecture", QSysInfo::currentCpuArchitecture());
    addInfoRow(osLayout, 5, "Computer name", QSysInfo::machineHostName());

    // Storage
    QGridLayout *storageLayout = nullptr;
    QFrame *storageCard = createInfoCard("Storage", &storageLayout);

    QStorageInfo storage(QStorageInfo::root());
    storage.refresh();

    QString totalStorage = "Not available";
    QString availableStorage = "Not available";
    QString usedStorage = "Not available";
    QString filesystem = "Not available";

    if (storage.isValid() && storage.isReady())
    {
        totalStorage = formatBytes(storage.bytesTotal());
        availableStorage = formatBytes(storage.bytesAvailable());

        qint64 used = storage.bytesTotal() - storage.bytesAvailable();

        if (used >= 0)
            usedStorage = formatBytes(static_cast<quint64>(used));

        filesystem = QString::fromUtf8(storage.fileSystemType());
    }

    addInfoRow(storageLayout, 0, "Total capacity", totalStorage);
    addInfoRow(storageLayout, 1, "Used space", usedStorage);
    addInfoRow(storageLayout, 2, "Available space", availableStorage);
    addInfoRow(storageLayout, 3, "File system", filesystem);

    grid->addWidget(hardwareCard, 0, 0);
    grid->addWidget(osCard, 0, 1);
    grid->addWidget(storageCard, 1, 0);

    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    grid->setRowStretch(2, 1);

    scrollArea->setWidget(content);
    mainLayout->addWidget(scrollArea, 1);
}

QString SystemInformationPage::getHardwareModel() const
{
#ifdef Q_OS_MACOS
    char buffer[256] = {};
    size_t size = sizeof(buffer);

    if (sysctlbyname("hw.model", buffer, &size, nullptr, 0) == 0)
        return QString::fromUtf8(buffer);

#elif defined(Q_OS_WIN)
    return readWindowsRegistryValue(
        L"HARDWARE\\DESCRIPTION\\System\\BIOS",
        L"SystemProductName"
    );

#elif defined(Q_OS_LINUX)
    QFile file("/sys/class/dmi/id/product_name");

    if (file.open(QIODevice::ReadOnly))
        return QString::fromUtf8(file.readAll()).trimmed();
#endif

    return {};
}

QString SystemInformationPage::getProcessorName() const
{
#ifdef Q_OS_MACOS
    char buffer[512] = {};
    size_t size = sizeof(buffer);

    if (sysctlbyname(
            "machdep.cpu.brand_string",
            buffer,
            &size,
            nullptr,
            0) == 0)
    {
        return QString::fromUtf8(buffer);
    }

    return "Apple Silicon";

#elif defined(Q_OS_WIN)
    return readWindowsRegistryValue(
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        L"ProcessorNameString"
    );

#elif defined(Q_OS_LINUX)
    QFile file("/proc/cpuinfo");

    if (file.open(QIODevice::ReadOnly))
    {
        while (!file.atEnd())
        {
            QString line = QString::fromUtf8(file.readLine());

            if (line.startsWith("model name"))
                return line.section(':', 1).trimmed();
        }
    }
#endif

    return {};
}

QString SystemInformationPage::getPhysicalCoreCount() const
{
#ifdef Q_OS_MACOS
    int cores = 0;
    size_t size = sizeof(cores);

    if (sysctlbyname("hw.physicalcpu", &cores, &size, nullptr, 0) == 0)
        return QString::number(cores);

#elif defined(Q_OS_WIN)
    return "Not available";

#elif defined(Q_OS_LINUX)
    QFile file("/proc/cpuinfo");

    if (file.open(QIODevice::ReadOnly))
    {
        std::set<std::pair<QString, QString>> cores;

        QString physicalId;
        QString coreId;

        while (!file.atEnd())
        {
            QString line = QString::fromUtf8(file.readLine()).trimmed();

            if (line.startsWith("physical id"))
                physicalId = line.section(':', 1).trimmed();

            else if (line.startsWith("core id"))
                coreId = line.section(':', 1).trimmed();

            else if (line.isEmpty())
            {
                if (!physicalId.isEmpty() && !coreId.isEmpty())
                    cores.insert({physicalId, coreId});

                physicalId.clear();
                coreId.clear();
            }
        }

        if (!physicalId.isEmpty() && !coreId.isEmpty())
            cores.insert({physicalId, coreId});

        if (!cores.empty())
            return QString::number(cores.size());
    }
#endif

    return {};
}

QString SystemInformationPage::getLogicalCoreCount() const
{
    int cores = QThread::idealThreadCount();

    return cores > 0 ? QString::number(cores) : QString();
}

QString SystemInformationPage::getInstalledMemory() const
{
#ifdef Q_OS_MACOS
    std::uint64_t memory = 0;
    size_t size = sizeof(memory);

    if (sysctlbyname("hw.memsize", &memory, &size, nullptr, 0) == 0)
        return formatBytes(memory);

#elif defined(Q_OS_WIN)
    MEMORYSTATUSEX memoryStatus = {};
    memoryStatus.dwLength = sizeof(memoryStatus);

    if (GlobalMemoryStatusEx(&memoryStatus))
        return formatBytes(memoryStatus.ullTotalPhys);

#elif defined(Q_OS_LINUX)
    long pages = sysconf(_SC_PHYS_PAGES);
    long pageSize = sysconf(_SC_PAGE_SIZE);

    if (pages > 0 && pageSize > 0)
    {
        return formatBytes(
            static_cast<quint64>(pages) *
            static_cast<quint64>(pageSize)
        );
    }
#endif

    return {};
}

QString SystemInformationPage::formatBytes(quint64 bytes) const
{
    if (bytes == 0)
        return "Not available";

    double gb = static_cast<double>(bytes) /
                (1024.0 * 1024.0 * 1024.0);

    return QString::number(gb, 'f', 2) + " GB";
}
