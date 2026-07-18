# Operating Systems Lab — Algorithm Implementations

C++ implementations of core OS algorithms covering **CPU scheduling**, **deadlock handling**, and **memory management**.

## Project Overview

This repository contains 11 C++ programs implementing fundamental operating system algorithms. Each implementation includes measurable metrics for comparing different approaches and understanding trade-offs.

### Categories

- **CPU Scheduling** (4 algorithms): FCFS, SJF, Priority, Round Robin
- **Deadlock Handling** (2 algorithms): Banker's Safety, Deadlock Detection
- **Memory Management** (4 algorithms): First Fit, Best Fit, Worst Fit, Fragmentation Analysis

---

## Quick Start

### Build

```bash
make              # Compile all programs
make clean        # Remove binaries
make rebuild      # Clean + compile
make help         # Show all targets
```

### Run

```bash
# Interactive mode
./fcfs
./sjf

# With command-line arguments
./fcfs 3 0 24 0 3 0 3
./sjf 3 0 24 0 3 0 3

# Demo all algorithms
make run-all
```

---

## CPU Scheduling Algorithms

CPU scheduling determines which process executes next. Key metrics: **waiting time** (time in ready queue) and **turnaround time** (arrival to completion).

### Algorithms

| Algorithm | Type | Preemptive | Avg Waiting | Avg Turnaround |
|-----------|------|------------|-------------|----------------|
| **FCFS** | FIFO queue | No | 17.0 | 27.0 |
| **SJF** | Shortest burst first | No | 3.0 | 13.0 |
| **Priority** | Priority-based | No | 10.0 | 20.0 |
| **Round Robin** | Time quantum | Yes | 6.33 | 16.33 |

### Comparison

**SJF is optimal** for minimizing waiting time (3.0 vs 17.0 in FCFS) but requires knowing burst times in advance. **Round Robin** is fairest (no starvation) but has higher overhead due to context switching. **Priority** allows importance-based scheduling but risks starvation of low-priority processes. **FCFS** is simplest but suffers from the convoy effect.

**When to use**:
- **FCFS**: Simple batch systems
- **SJF**: Batch systems optimizing throughput
- **Priority**: Real-time systems
- **Round Robin**: Interactive/time-sharing systems

---

## Deadlock Handling

A deadlock occurs when processes wait indefinitely for resources held by each other.

### Approaches

| Algorithm | Strategy | Purpose | Overhead |
|-----------|----------|---------|----------|
| **Banker's Algorithm** | Avoidance | Check if state is safe before allocating | High |
| **Deadlock Detection** | Detection | Find existing deadlocks | Medium |

### Comparison

**Banker's Algorithm** prevents deadlocks by ensuring the system always stays in a safe state. It requires processes to declare maximum resource needs upfront and restricts allocation accordingly. **Deadlock Detection** allows processes to allocate freely and periodically checks for deadlocks, enabling higher resource utilization but requiring recovery mechanisms.

**Trade-off**: Banker's sacrifices utilization for safety; Detection maximizes utilization but needs recovery strategies (process termination, resource preemption).

---

## Memory Management

Contiguous memory allocation assigns processes to free memory blocks. The allocation strategy affects fragmentation and success rate.

### Algorithms

| Algorithm | Strategy | Processes Allocated | Internal Fragmentation | Speed |
|-----------|----------|-------------------|----------------------|-------|
| **First Fit** | First suitable block | 3/4 | Moderate | Fastest |
| **Best Fit** | Smallest suitable block | 4/4 ✅ | 433 (lowest) | Slowest |
| **Worst Fit** | Largest block | 3/4 | High | Medium |

### Comparison

**Best Fit** minimizes internal fragmentation by finding the tightest fit, succeeding in allocating all 4 processes in our test case. **First Fit** is fastest (stops at first match) but may leave unusable fragments. **Worst Fit** is generally poor — it wastes memory by allocating large blocks to small processes.

**Real-world usage**: First Fit is most common (Linux approximates this). Best Fit principles are used in compaction. Worst Fit is rarely used.

---

## Usage Examples

```bash
# Compare CPU schedulers (same input)
./fcfs 3 0 24 0 3 0 3
./sjf 3 0 24 0 3 0 3
./priority 3 0 24 2 0 3 1 0 3 3
./round_robin 3 2 0 24 0 3 0 3

# Compare memory allocation (same blocks/processes)
./first_fit 5 4 100 500 200 300 600 212 417 112 426
./best_fit 5 4 100 500 200 300 600 212 417 112 426

# Banker's algorithm (classic example)
./bankers 5 3 3 3 2 7 5 3 3 2 2 9 0 2 2 2 2 4 3 3 0 1 0 2 0 0 3 0 2 2 1 1 0 0 2
```

---

## Learning Objectives

1. Compare CPU scheduling algorithms by measurable metrics (waiting time, turnaround time)
2. Understand deadlock prevention vs detection trade-offs
3. Analyze fragmentation types and allocation strategy impacts
4. Implement OS algorithms in C++ with practical constraints

---

## Project Structure

```
├── fcfs_scheduling.cpp          # FCFS scheduler
├── fcfs_arrival_order.cpp       # FCFS (sorted by arrival)
├── sjf_scheduling.cpp           # Shortest Job First
├── priority_scheduling.cpp      # Priority scheduling
├── round_robin.cpp              # Round Robin
├── bankers_safety.cpp           # Banker's algorithm
├── deadlock_detection.cpp       # Deadlock detection
├── first_fit.cpp                # First Fit allocation
├── best_fit.cpp                 # Best Fit allocation
├── worst_fit.cpp                # Worst Fit allocation
├── memory_allocation_fragmentation.cpp  # Fragmentation analysis
├── Makefile
└── README.md
```

---

## Notes

- Programs use fixed-size arrays (limits: ~10-100 processes/blocks)
- All algorithms support both interactive and command-line modes

---

## License

Educational material for Operating Systems laboratory coursework.