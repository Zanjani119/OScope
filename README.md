# OScope

### Smart Process & Resource Monitor

OScope is a desktop application built with C++ and Qt 6 that combines real-time system monitoring with interactive operating system simulations.

It provides a unified environment to monitor system resources, inspect running processes, explore CPU scheduling algorithms, and understand memory management concepts through practical simulations.

---

## Features

### 1. System Overview
- Real-time CPU monitoring
- Memory usage monitoring
- System activity overview

### 2. Process Monitoring
- View currently running processes
- Monitor process IDs (PID)
- View CPU usage per process
- Monitor memory consumption
- View thread counts
- Search processes by name or PID

### 3. Performance Monitoring
- CPU performance monitoring
- Memory usage monitoring
- Disk activity monitoring
- Network activity monitoring

### 4. CPU Scheduling Simulator

Explore and compare CPU scheduling algorithms:

- First Come First Serve (FCFS)
- Shortest Job First (SJF)
- Priority Scheduling
- Round Robin (RR)

Visualize scheduling execution through Gantt charts and analyze waiting time, turnaround time, response time, CPU utilization, and other scheduling metrics.

### 5. Memory Management Simulator

Explore page replacement algorithms:

- FIFO (First In First Out)
- LRU (Least Recently Used)
- Optimal Page Replacement

Visualize page references, memory frames, page hits, page faults, and replacement decisions.

### 6. System Information
View hardware and operating system information, including:

- Processor information
- Physical and logical CPU cores
- Installed RAM
- Operating system and kernel information
- System architecture
- Storage capacity and usage

### 7. Settings
- Configurable monitoring refresh interval
- Pause and resume monitoring
- Application information

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Core programming language |
| Qt 6 Widgets | Desktop graphical interface |
| CMake | Build system |
| macOS APIs | System monitoring and process information |
| Git | Version control |
| GitHub | Source code hosting |

---

## Current Platform Support

| Platform | Status |
|---|---|
| macOS | Supported |
| Windows | Not yet supported |
| Linux | Not yet supported |

OScope currently uses macOS-specific system monitoring implementations. Windows and Linux support require additional platform-specific implementations.

---

## Getting Started

### Requirements

- macOS
- C++17 compatible compiler
- CMake
- Qt 6 with Widgets module
- Git

### Clone the Repository

```bash
git clone https://github.com/Zanjani119/OScope.git
```

Navigate to the project directory:

```bash
cd OScope
```

### Configure the Project

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```

### Run

```bash
./build/OScope
```

---

## Project Structure

```text
OScope/
├── src/
│   ├── app/
│   ├── ui/
│   ├── monitoring/
│   ├── platform/
│   ├── scheduling/
│   └── memory/
├── tests/
├── CMakeLists.txt
├── .gitignore
└── README.md
```

---

## Project Goals

OScope aims to bridge theoretical operating system concepts with practical system monitoring.

It combines real system information with educational simulations to make operating system concepts easier to explore and understand.

---

## Author

**Abdul Raheem Shah**

GitHub: [@Zanjani119](https://github.com/Zanjani119)

---

## Project Status

Currently developed for macOS using C++17 and Qt 6.

Cross-platform support and downloadable releases are planned for future development.
