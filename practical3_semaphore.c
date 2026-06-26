/*
 * CSC 308 - Operating Systems
 * Practical Session 3: Semaphore Implementation in C
 * Objective: Compare mutex locks and semaphores for protecting shared resources
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS     6
#define INCREMENT_COUNT 1000
#define MAX_CONCURRENT  3  // Allow up to 3 threads simultaneously (counting semaphore)

// Shared counters
int counter_mutex = 0;
int counter_semaphore = 0;

// Synchronization primitives
pthread_mutex_t mutex;
sem_t binary_sem;    // Binary semaphore (behaves like mutex)
sem_t counting_sem;  // Counting semaphore (allows MAX_CONCURRENT threads)

int active_threads = 0; // Track concurrent threads for demonstration

// --- Thread using Mutex ---
void *thread_with_mutex(void *arg) {
    for (int i = 0; i < INCREMENT_COUNT; i++) {
        pthread_mutex_lock(&mutex);
        counter_mutex++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

// --- Thread using Binary Semaphore ---
void *thread_with_binary_sem(void *arg) {
    for (int i = 0; i < INCREMENT_COUNT; i++) {
        sem_wait(&binary_sem);
        counter_semaphore++;
        sem_post(&binary_sem);
    }
    return NULL;
}

// --- Thread using Counting Semaphore ---
void *thread_with_counting_sem(void *arg) {
    int id = *(int *)arg;

    sem_wait(&counting_sem); // Acquire one slot

    // Track how many threads are active at the same time
    pthread_mutex_lock(&mutex);
    active_threads++;
    printf("  Thread %d entered | Active threads: %d/%d\n", id, active_threads, MAX_CONCURRENT);
    pthread_mutex_unlock(&mutex);

    // Simulate work
    struct timespec ts = {0, 200000000}; // 200ms
    nanosleep(&ts, NULL);

    pthread_mutex_lock(&mutex);
    active_threads--;
    printf("  Thread %d leaving | Active threads: %d/%d\n", id, active_threads, MAX_CONCURRENT);
    pthread_mutex_unlock(&mutex);

    sem_post(&counting_sem); // Release one slot
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    struct timespec start, end;

    // === Part 1: Mutex vs Binary Semaphore Performance ===
    printf("=== Part 1: Mutex vs Binary Semaphore ===\n");

    pthread_mutex_init(&mutex, NULL);
    sem_init(&binary_sem, 0, 1);

    // Time the mutex approach
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_create(&threads[i], NULL, thread_with_mutex, NULL);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);
    clock_gettime(CLOCK_MONOTONIC, &end);
    long mutex_time = (end.tv_sec - start.tv_sec) * 1000000 +
                      (end.tv_nsec - start.tv_nsec) / 1000;

    // Time the binary semaphore approach
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_create(&threads[i], NULL, thread_with_binary_sem, NULL);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);
    clock_gettime(CLOCK_MONOTONIC, &end);
    long sem_time = (end.tv_sec - start.tv_sec) * 1000000 +
                    (end.tv_nsec - start.tv_nsec) / 1000;

    printf("Mutex counter result:     %d (expected %d)\n", counter_mutex, NUM_THREADS * INCREMENT_COUNT);
    printf("Semaphore counter result: %d (expected %d)\n", counter_semaphore, NUM_THREADS * INCREMENT_COUNT);
    printf("Mutex time:     %ld microseconds\n", mutex_time);
    printf("Semaphore time: %ld microseconds\n", sem_time);
    printf("Takeaway: Both correct, mutex is simpler for binary exclusion.\n\n");

    // === Part 2: Counting Semaphore Demo ===
    printf("=== Part 2: Counting Semaphore (allows %d threads at once) ===\n", MAX_CONCURRENT);
    sem_init(&counting_sem, 0, MAX_CONCURRENT);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_with_counting_sem, &ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("Takeaway: Counting semaphore ideal for resource pools (e.g., DB connections).\n\n");

    // === Discussion ===
    printf("=== Discussion ===\n");
    printf("Use a MUTEX when:             Only 1 thread should access a resource at a time.\n");
    printf("Use a COUNTING SEMAPHORE when: Multiple threads can share a limited resource pool.\n");
    printf("Examples: DB connection pools, thread pools, printer queues.\n");

    // Clean up
    pthread_mutex_destroy(&mutex);
    sem_destroy(&binary_sem);
    sem_destroy(&counting_sem);

    return 0;
}

/*
 * Compile: gcc -o practical3_semaphore practical3_semaphore.c -lpthread
 * Run:     ./practical3_semaphore
 *
 * Key Takeaway:
 *   - Semaphores are more flexible (counting), but mutexes are simpler for binary exclusion
 *   - Counting semaphores are ideal for resource pools (databases, printers, connection pools)
 */
