# Results Explanation

This document explains the output of each algorithm when run with sample data.

## CPU Scheduling Results

All CPU scheduling algorithms use the same 3 processes (P0, P1, P2) with burst times 24, 3, and 3, all arriving at time 0.

### FCFS (First Come First Serve)
- **Average Waiting Time**: 17.0
- **Average Turnaround Time**: 27.0
- **Explanation**: Processes run in input order (P0 → P1 → P2). The long process (P0, burst=24) blocks all others, causing high waiting times.

### SJF (Shortest Job First)
- **Average Waiting Time**: 3.0
- **Average Turnaround Time**: 13.0
- **Explanation**: Shortest jobs run first (P1 → P2 → P0). This minimizes average waiting time by 82% compared to FCFS.

### Priority Scheduling
- **Average Waiting Time**: 10.0
- **Average Turnaround Time**: 20.0
- **Explanation**: Processes run by priority (P1=1 → P0=2 → P2=3). Balances efficiency and importance.

### Round Robin (quantum=2)
- **Average Waiting Time**: 6.33
- **Average Turnaround Time**: 16.33
- **Explanation**: Each process gets 2 time units cyclically. Fair but higher context switching overhead.

**Key Insight**: SJF is optimal for efficiency, Round Robin is fairest, FCFS is simplest but least efficient.

---

## Memory Management Results

All memory algorithms use blocks [100, 500, 200, 300, 600] and processes [212, 417, 112, 426].

### First Fit
- **Processes Allocated**: 3/4
- **Explanation**: Allocates to first suitable block. P4 (426) cannot fit in remaining blocks.

### Best Fit
- **Processes Allocated**: 4/4
- **Internal Fragmentation**: 433
- **Explanation**: Finds smallest sufficient block for each process. Successfully allocates all processes with minimal wasted space.

### Worst Fit
- **Processes Allocated**: 3/4
- **Explanation**: Allocates to largest block, wasting memory. P4 (426) cannot fit after large blocks are consumed.

### Fragmentation Analysis
- **Internal Fragmentation**: 659
- **External Fragmentation**: 300
- **Explanation**: Measures wasted space inside allocated blocks (internal) and free blocks too small for remaining processes (external).

**Key Insight**: Best Fit maximizes allocation success and minimizes internal fragmentation. First Fit is fastest but less efficient.

---

## Deadlock Handling Results

Both algorithms use 5 processes, 3 resource types, with Available = [3, 3, 2].

### Banker's Algorithm
- **Result**: Safe sequence found: P1 → P3 → P4 → P0 → P2
- **Explanation**: The system is in a safe state. Processes can complete in this order without deadlock.

### Deadlock Detection
- **Result**: No deadlock detected
- **Explanation**: All processes can complete with available resources. System is safe.

**Key Insight**: Banker's Algorithm prevents deadlocks by design. Deadlock Detection identifies existing deadlocks. Both use similar safety-check logic but serve different purposes.