# Operating Systems Lab - Makefile
# This Makefile compiles all OS algorithm implementations

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++11 -Wall -Wextra

# Source files
SOURCES = fcfs_scheduling.cpp \
          sjf_scheduling.cpp \
          priority_scheduling.cpp \
          round_robin.cpp \
          bankers_safety.cpp \
          deadlock_detection.cpp \
          first_fit.cpp \
          best_fit.cpp \
          worst_fit.cpp \
          memory_allocation_fragmentation.cpp

# Executable targets
TARGETS = fcfs \
          sjf \
          priority \
          round_robin \
          bankers \
          deadlock \
          first_fit \
          best_fit \
          worst_fit \
          fragmentation

# Default target - compile all
all: $(TARGETS)

# CPU Scheduling Algorithms
fcfs: fcfs_scheduling.cpp
	$(CXX) $(CXXFLAGS) -o fcfs fcfs_scheduling.cpp

sjf: sjf_scheduling.cpp
	$(CXX) $(CXXFLAGS) -o sjf sjf_scheduling.cpp

priority: priority_scheduling.cpp
	$(CXX) $(CXXFLAGS) -o priority priority_scheduling.cpp

round_robin: round_robin.cpp
	$(CXX) $(CXXFLAGS) -o round_robin round_robin.cpp

# Deadlock Handling
bankers: bankers_safety.cpp
	$(CXX) $(CXXFLAGS) -o bankers bankers_safety.cpp

deadlock: deadlock_detection.cpp
	$(CXX) $(CXXFLAGS) -o deadlock deadlock_detection.cpp

# Memory Management
first_fit: first_fit.cpp
	$(CXX) $(CXXFLAGS) -o first_fit first_fit.cpp

best_fit: best_fit.cpp
	$(CXX) $(CXXFLAGS) -o best_fit best_fit.cpp

worst_fit: worst_fit.cpp
	$(CXX) $(CXXFLAGS) -o worst_fit worst_fit.cpp

fragmentation: memory_allocation_fragmentation.cpp
	$(CXX) $(CXXFLAGS) -o fragmentation memory_allocation_fragmentation.cpp

# Run individual programs (requires manual input)
run-fcfs: fcfs
	./fcfs

run-sjf: sjf
	./sjf

run-priority: priority
	./priority

run-round_robin: round_robin
	./round_robin

run-bankers: bankers
	./bankers

run-deadlock: deadlock
	./deadlock

run-first_fit: first_fit
	./first_fit

run-best_fit: best_fit
	./best_fit

run-worst_fit: worst_fit
	./worst_fit

run-fragmentation: fragmentation
	./fragmentation

# Run all CPU scheduling algorithms
run-cpu-scheduling: fcfs sjf priority round_robin
	@echo "=== Running FCFS ==="
	@./fcfs 3 0 24 0 3 0 3
	@echo ""
	@echo "=== Running SJF ==="
	@./sjf 3 0 24 0 3 0 3
	@echo ""
	@echo "=== Running Priority ==="
	@./priority 3 0 24 2 0 3 1 0 3 3
	@echo ""
	@echo "=== Running Round Robin ==="
	@./round_robin 3 2 0 24 0 3 0 3

# Run all memory management algorithms
run-memory-management: first_fit best_fit worst_fit fragmentation
	@echo "=== Running First Fit ==="
	@./first_fit 5 4 100 500 200 300 600 212 417 112 426
	@echo ""
	@echo "=== Running Best Fit ==="
	@./best_fit 5 4 100 500 200 300 600 212 417 112 426
	@echo ""
	@echo "=== Running Worst Fit ==="
	@./worst_fit
	@echo ""
	@echo "=== Running Fragmentation Analysis ==="
	@./fragmentation 5 4 100 500 200 300 600 212 417 112 426

# Run all algorithms
run-all: run-cpu-scheduling run-memory-management
	@echo ""
	@echo "=== Running Banker's Algorithm ==="
	@./bankers 5 3 3 3 2 7 5 3 3 2 2 9 0 2 2 2 2 4 3 3 0 1 0 2 0 0 3 0 2 2 1 1 0 0 2
	@echo ""
	@echo "=== Running Deadlock Detection ==="
	@./deadlock 5 3 3 3 2 7 5 3 3 2 2 9 0 2 2 2 2 4 3 3 0 1 0 2 0 0 3 0 2 2 1 1 0 0 2

# Clean compiled binaries
clean:
	rm -f $(TARGETS)

# Rebuild everything
rebuild: clean all

# Help target
help:
	@echo "Operating Systems Lab - Makefile Commands"
	@echo ""
	@echo "Compilation:"
	@echo "  make              - Compile all programs"
	@echo "  make all          - Compile all programs"
	@echo "  make clean        - Remove all compiled binaries"
	@echo "  make rebuild      - Clean and recompile all programs"
	@echo ""
	@echo "Run individual programs (requires manual input):"
	@echo "  make run-fcfs             - Run FCFS scheduling"
	@echo "  make run-sjf              - Run SJF scheduling"
	@echo "  make run-priority         - Run Priority scheduling"
	@echo "  make run-round_robin      - Run Round Robin scheduling"
	@echo "  make run-bankers          - Run Banker's Algorithm"
	@echo "  make run-deadlock         - Run Deadlock Detection"
	@echo "  make run-first_fit        - Run First Fit memory allocation"
	@echo "  make run-best_fit         - Run Best Fit memory allocation"
	@echo "  make run-worst_fit        - Run Worst Fit memory allocation"
	@echo "  make run-fragmentation    - Run Fragmentation analysis"
	@echo ""
	@echo "Run all algorithms with sample input:"
	@echo "  make run-cpu-scheduling    - Run all CPU scheduling algorithms"
	@echo "  make run-memory-management - Run all memory management algorithms"
	@echo "  make run-all              - Run all algorithms"
	@echo ""
	@echo "  make help                 - Display this help message"

.PHONY: all clean rebuild help \
        run-fcfs run-sjf run-priority run-round_robin \
        run-bankers run-deadlock \
        run-first_fit run-best_fit run-worst_fit run-fragmentation \
        run-cpu-scheduling run-memory-management run-all