# CSC 308 - Operating Systems: Practical Sessions

Week 8 practical assignments covering synchronization and inter-process communication in C.

---

## Practical Sessions

### Practical 1: Mutex Lock Demonstration
Demonstrates mutual exclusion using `pthread` mutex locks.
- Runs a shared counter **with** and **without** a mutex
- Shows race conditions when mutex is absent

**Compile & Run:**
```bash
gcc -o practical1_mutex practical1_mutex.c -lpthread
./practical1_mutex
```

---

### Practical 2: Producer-Consumer Simulation
Implements the classic Producer-Consumer problem using POSIX semaphores and a circular buffer.
- Uses `mutex(1)`, `empty(N)`, `full(0)` semaphores
- Consumer is slower than producer — watch the buffer fill up!

**Compile & Run:**
```bash
gcc -o practical2_producer_consumer practical2_producer_consumer.c -lpthread
./practical2_producer_consumer
```

---

### Practical 3: Semaphore Implementation in C
Compares mutex locks vs binary and counting semaphores.
- Benchmarks mutex vs binary semaphore performance
- Demonstrates counting semaphore allowing 3 threads simultaneously

**Compile & Run:**
```bash
gcc -o practical3_semaphore practical3_semaphore.c -lpthread
./practical3_semaphore
```

---

### Practical 4: Shared Memory Programming
Implements inter-process communication (IPC) using shared memory and semaphores.
- Parent writes to shared memory, child reads it
- Uses semaphore synchronization to avoid race conditions
- Proper cleanup with `shmdt()` and `shmctl(IPC_RMID)`

**Compile & Run:**
```bash
gcc -o practical4_shared_memory practical4_shared_memory.c -lpthread
./practical4_shared_memory
```

---

## Key Functions Summary

| Practical | Key Functions |
|-----------|--------------|
| 1 - Mutex | `pthread_mutex_init`, `pthread_mutex_lock`, `pthread_mutex_unlock`, `pthread_mutex_destroy` |
| 2 - Producer-Consumer | `sem_init`, `sem_wait`, `sem_post`, `sem_destroy` |
| 3 - Semaphore | `sem_init`, `sem_wait`, `sem_post`, `sem_destroy` |
| 4 - Shared Memory | `shmget`, `shmat`, `shmdt`, `shmctl` |

---

## Requirements
- Linux OS (Ubuntu recommended)
- GCC compiler
- POSIX threads library (`-lpthread` flag)
