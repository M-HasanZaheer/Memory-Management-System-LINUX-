# Memory Management System
### Paging, Virtual Memory and Page Replacement Simulation

## 1. Project Overview

The Memory Management System is a C++-based Operating Systems semester project developed to simulate important memory management techniques used by modern operating systems.

The project demonstrates memory allocation and deallocation, paging, logical-to-physical address translation, demand paging, and different page replacement algorithms.

It provides a menu-driven terminal interface that allows users to interact with and observe memory management operations.

## 2. Project Objectives

- Understand memory allocation and deallocation.
- Simulate paging and physical memory frames.
- Demonstrate logical-to-physical address translation.
- Understand demand paging and page faults.
- Implement and compare page replacement algorithms.
- Calculate page hits, page faults, and performance ratios.
- Display memory utilization and available memory.

## 3. Features

### Memory Management
- Memory allocation and deallocation.
- Fixed memory capacity of 1024 KB.
- Memory block identification and status tracking.
- Used and available memory calculation.
- Memory utilization percentage.
- Terminal-based memory visualization bar.

### Paging Management
- Paging initialization.
- Page table management.
- Physical frame management.
- Demand paging.
- Logical address translation.
- Page hit and page fault tracking.

### Page Replacement Algorithms
The system implements four page replacement algorithms:

1. **FIFO (First In First Out):** Replaces the page that entered memory first.
2. **LRU (Least Recently Used):** Replaces the page that has not been used for the longest time.
3. **Optimal:** Replaces the page whose next use is farthest in the future.
4. **Clock:** Uses reference bits and a circular pointer to implement second-chance replacement.

### Performance Analysis
- Page hit count.
- Page fault count.
- Hit ratio.
- Fault ratio.
- Comparison of all four algorithms using the same page reference string.

## 4. Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / G++
- **Build Tool:** GNU Make
- **Standard:** C++17
- **Operating System:** Linux / Ubuntu

## 5. Project Structure

```text
Memory-Management-System/
│
├── Makefile
├── README.md
│
├── build/
│   └── memory_manager
│
├── docs/
│
├── include/
│   ├── memory_manager.h
│   ├── page_replacement.h
│   └── paging_manager.h
│
├── samples/
│
├── src/
│   ├── main.cpp
│   ├── memory_manager.cpp
│   ├── page_replacement.cpp
│   └── paging_manager.cpp
│
└── tests/
    └── test_cases.txt
```

## 6. Compilation and Execution

### Requirements

Install the required development tools:

```bash
sudo apt update
sudo apt install build-essential make git -y
```

### Compile the Project

Navigate to the project directory:

```bash
cd ~/Memory-Management-System
```

Compile the source files:

```bash
make
```

### Run the Project

```bash
./build/memory_manager
```

### Clean Build Files

```bash
make clean
```

## 7. Main Menu

The application provides the following options:

| Option | Function |
|---|---|
| 1 | Memory Allocation |
| 2 | Memory Deallocation |
| 3 | Display Memory Blocks |
| 4 | Initialize Paging |
| 5 | Display Page Table |
| 6 | Address Translation |
| 7 | Page Replacement Algorithms |
| 8 | Performance Comparison |
| 9 | Paging Statistics |
| 0 | Exit |

## 8. Performance Comparison

The system compares FIFO, LRU, Optimal, and Clock using the same page reference string and frame count.

It displays:
- Total page hits.
- Total page faults.
- Hit ratio.
- Fault ratio.

This allows users to understand how different replacement strategies affect memory performance.

## 9. Educational Scope and Limitations

This project is an educational simulator. It demonstrates memory management concepts through simulated memory blocks, pages, and frames. It does not directly manage the computer's actual physical RAM or replace the memory manager of an operating system.

The Optimal algorithm requires a complete future page reference string and is therefore used in the standalone page replacement simulation.

## 10. Conclusion

The Memory Management System demonstrates essential Operating Systems memory management concepts through a practical C++ implementation. It combines memory allocation, paging, address translation, demand paging, page replacement, and performance comparison in one menu-driven application.

The project provides a practical understanding of how operating systems manage memory and handle page replacement decisions.
