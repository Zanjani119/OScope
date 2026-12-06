
cmake_minimum_required(VERSION 3.20)

project(OScope VERSION 1.4.7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(OScope
    src/app/MainWindow.h
    src/app/MainWindow.cpp

    src/ui/Theme.h
    src/ui/Theme.cpp
    src/ui/icons.qrc
    src/ui/TelemetryGraph.h
    src/ui/TelemetryGraph.cpp
    src/ui/OverviewPage.h
    src/ui/OverviewPage.cpp
    src/ui/ProcessesPage.h
    src/ui/ProcessesPage.cpp
    src/ui/PerformancePage.h
    src/ui/PerformancePage.cpp
    src/ui/SchedulerPage.h
    src/ui/SchedulerPage.cpp
    src/ui/SystemInformationPage.h
    src/ui/SystemInformationPage.cpp
    src/ui/SettingsPage.h
    src/ui/SettingsPage.cpp

    src/monitoring/SystemStats.h
    src/monitoring/SystemMonitor.h
    src/monitoring/SystemMonitor.cpp

    src/monitoring/ProcessMonitor.h
    src/monitoring/ProcessMonitor.cpp
    src/monitoring/processes/ProcessInfo.h


    src/platform/SystemInfoProvider.h
    src/platform/MacOSSystemInfoProvider.h
    src/platform/MacOSSystemInfoProvider.cpp
    src/platform/MacOSProcessProvider.h
    src/platform/MacOSProcessProvider.cpp

    src/scheduling/Scheduler.h
    src/scheduling/Scheduler.cpp
    src/scheduling/Process.h
    src/scheduling/ScheduleResult.h
    src/scheduling/algorithms/FCFS.h
    src/scheduling/algorithms/FCFS.cpp
    src/scheduling/algorithms/SJF.h
    src/scheduling/algorithms/SJF.cpp
    src/scheduling/algorithms/Priority.h
    src/scheduling/algorithms/Priority.cpp

    src/scheduling/algorithms/RoundRobin.h
    src/scheduling/algorithms/RoundRobin.cpp

    src/memory/MemorySimulator.h
    src/memory/MemorySimulator.cpp

    src/memory/models/Page.h
    src/memory/models/MemoryFrame.h
    src/memory/models/PageReplacementStep.h

    src/memory/algorithms/FIFO.h
    src/memory/algorithms/FIFO.cpp
    src/memory/algorithms/LRU.h
    src/memory/algorithms/LRU.cpp
    src/memory/algorithms/Optimal.h
    src/memory/algorithms/Optimal.cpp
    src/ui/memory/PageReplacementWidget.h
    src/ui/memory/PageReplacementWidget.cpp
    
)

target_compile_definitions(OScope PRIVATE OSCOPE_VERSION="${PROJECT_VERSION}")
target_link_libraries(OScope PRIVATE Qt6::Widgets)
