/*
 * CSC 308 - Operating Systems
 * Practical Session 4: Shared Memory Programming
 * Objective: Implement inter-process communication using shared memory
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <fcntl.h>

#define SHM_SIZE    1024
#define SEM_NAME    "/csc308_sem"

// Shared memory structure
typedef struct {
    char message[SHM_SIZE]; // Message buffer
    int  data_ready;        // Flag: 1 = data written, 0 = empty
} SharedMemory;

int main() {
    printf("=== Shared Memory IPC Demonstration ===\n\n");

    // Step 1: Create shared memory segment using shmget()
    key_t key = ftok(".", 'R'); // Generate a unique key
    int shmid = shmget(key, sizeof(SharedMemory), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget failed");
        exit(1);
    }
    printf("[Main] Shared memory segment created (ID: %d)\n", shmid);

    // Create a named semaphore for synchronization
    sem_unlink(SEM_NAME); // Remove if exists from previous run
    sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0666, 0); // Init to 0 (locked)
    if (sem == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    // Step 2: Fork a child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);

    } else if (pid == 0) {
        // ===== CHILD PROCESS (Consumer / Reader) =====

        // Attach to shared memory
        SharedMemory *shm = (SharedMemory *)shmat(shmid, NULL, 0);
        if (shm == (void *)-1) {
            perror("shmat failed (child)");
            exit(1);
        }

        printf("[Child]  Attached to shared memory. Waiting for data...\n");

        // Step 4: Synchronize - wait until parent writes data
        sem_wait(sem); // Block until parent signals

        // Step 3: Read data from shared memory
        printf("[Child]  Data received!\n");
        printf("[Child]  Message: \"%s\"\n", shm->message);
        printf("[Child]  Data ready flag: %d\n", shm->data_ready);

        // Detach shared memory
        shmdt(shm);

        printf("[Child]  Detached from shared memory. Exiting.\n");
        exit(0);

    } else {
        // ===== PARENT PROCESS (Producer / Writer) =====

        // Attach to shared memory
        SharedMemory *shm = (SharedMemory *)shmat(shmid, NULL, 0);
        if (shm == (void *)-1) {
            perror("shmat failed (parent)");
            exit(1);
        }

        printf("[Parent] Attached to shared memory.\n");

        // Simulate some work before writing
        sleep(1);

        // Step 3: Write data to shared memory
        strcpy(shm->message, "Hello from Parent Process via Shared Memory!");
        shm->data_ready = 1;
        printf("[Parent] Data written to shared memory.\n");
        printf("[Parent] Message: \"%s\"\n", shm->message);

        // Step 4: Signal child that data is ready
        sem_post(sem);
        printf("[Parent] Child signaled. Waiting for child to finish...\n");

        // Wait for child process to finish
        wait(NULL);

        // Step 5: Clean up - detach and remove shared memory
        shmdt(shm);                      // Detach
        shmctl(shmid, IPC_RMID, NULL);   // Remove shared memory segment
        sem_close(sem);
        sem_unlink(SEM_NAME);

        printf("[Parent] Shared memory removed. IPC complete!\n\n");
    }

    // === Applications ===
    printf("=== Real-World Applications of Shared Memory ===\n");
    printf("1. Database servers   - Sharing buffer pools between processes\n");
    printf("2. Web servers        - Sharing cache between worker processes\n");
    printf("3. Scientific computing - Sharing large datasets between parallel processes\n");
    printf("4. Real-time systems  - Low-latency IPC between time-critical processes\n\n");
    printf("Key Insight: Shared memory + semaphores = foundation of high-performance IPC in Linux!\n");

    return 0;
}

/*
 * Compile: gcc -o practical4_shared_memory practical4_shared_memory.c -lpthread
 * Run:     ./practical4_shared_memory
 *
 * Key Functions Used:
 *   shmget()         - Create/access a shared memory segment
 *   shmat()          - Attach shared memory to process address space
 *   shmdt()          - Detach shared memory from process
 *   shmctl(IPC_RMID) - Remove/destroy the shared memory segment
 *   sem_open/wait/post/close/unlink - Semaphore synchronization
 */
