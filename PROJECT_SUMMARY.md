# Parallel Computing Project - Thread Synchronization

## Project Objective
Implement two different approaches to parallel summation of sqrt(sqrt(i)) for i from 1 to m using n threads:
1. **Atomic approach** using mutex locks for thread synchronization
2. **Reduction approach** using parallel reduction with partner-based synchronization

---

## Critical Files

### 1. `thr_atomic.c` - Mutex-Based Parallel Summation
**Purpose:** Divide work among n threads, each computing partial sums, then combine results using mutex locks.

**Key Implementation:**
- Global shared variable `sum` protected by `pthread_mutex_t lock`
- Work partitioning: Each thread computes range `[tid*(m/n)+1, (tid+1)*(m/n)]`
- Critical section: Adding local sum to global sum (mutex-protected)

**Key Bugs Fixed:**
1. Missing `pthread_t thr[n]` array declaration
2. Last thread range adjustment: `if (tid == n-1) end = m;`
3. Corrected loop range from `i=1; i<=m` to `i=start; i<=end`
4. Fixed type casting: changed loop variable from `int` to `long` to match `pthread_create` argument

---

### 2. `thr_reduce.c` - Parallel Reduction
**Purpose:** Implement tree-based parallel reduction where threads pair up in phases to combine results without mutex locks.

**Key Implementation:**
- Dynamic memory allocation: `sum = (double*)malloc(n*sizeof(double))`
- Partner calculation: `partner = tid ^ d` (XOR operation)
- Distance halving per phase: `for (d = n/2; d > 0; d >>= 1)`
- Thread synchronization: `pthread_join(thr[partner], NULL)` - only higher-indexed threads wait for partners
- Condition to break: `if (tid < n-d) break;` ensures only active threads participate in each phase

**Algorithm Flow:**
- **Phase 1:** Distance = n/2, threads pair (0↔4, 1↔5, 2↔6, 3↔7)
- **Phase 2:** Distance = n/4, threads pair (4↔6, 5↔7)
- **Phase 3:** Distance = n/8, threads pair (6↔7)
- Final result stored in `sum[n-1]`

**Key Bugs Fixed:**
1. Changed `sum` from scalar to array: `double* sum`
2. Added dynamic memory allocation for `thr` and `sum` arrays
3. Moved parallel reduction logic into `worker()` function (no separate function needed)
4. Used `pthread_exit(NULL)` in main to keep worker threads alive
5. Fixed phase ordering with `pthread_join(thr[partner])` in worker function

---

## Verification Results
Both implementations produce identical results: **838852.479554** for input (8 threads, 65535 range)

### Performance Difference:
- **thr_atomic:** Uses locks (potential contention), simpler logic
- **thr_reduce:** Lock-free (better scalability), logarithmic phases (log₂n)

---

## Compilation & Execution
```bash
# Compile
gcc -pthread thr_atomic.c -lm -o thr_atomic
gcc -pthread thr_reduce.c -lm -o thr_reduce

# Run (n threads, m range)
./thr_atomic 8 65535
./thr_reduce 8 65535
```

---

## Learning Outcomes
1. Understanding critical sections and mutex synchronization
2. Implementing lock-free parallel algorithms using reduction patterns
3. Proper thread lifecycle management (create, join, exit)
4. Memory management with dynamic allocation in multithreaded programs
5. Debugging race conditions and synchronization issues
