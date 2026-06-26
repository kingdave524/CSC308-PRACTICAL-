/*
 * CSC 308 - Operating Systems
 * Practical Session 1: Mutex Lock Demonstration
 * Objective: Demonstrate mutual exclusion using pthread mutex locks
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define INCREMENT_COUNT 1000

// Shared counter
int counter_with_mutex = 0;
int counter_without_mutex = 0;

// Mutex lock
pthread_mutex_t mutex;

// Thread function WITH mutex protection
void *increment_with_mutex(void *arg) {
    for (int i = 0; i < INCREMENT_COUNT; i++) {
        pthread_mutex_lock(&mutex);   // Lock before accessing shared resource
        counter_with_mutex++;
        pthread_mutex_unlock(&mutex); // Unlock after done
    }
    return NULL;
}

// Thread function WITHOUT mutex protection (race condition!)
void *increment_without_mutex(void *arg) {
    for (int i = 0; i < INCREMENT_COUNT; i++) {
        counter_without_mutex++; // NOT protected - race condition!
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // --- Test WITHOUT Mutex ---
    printf("=== WITHOUT Mutex ===\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Expected counter: %d\n", NUM_THREADS * INCREMENT_COUNT);
    printf("Actual counter:   %d\n", counter_without_mutex);
    printf("Result: %s\n\n", 
        counter_without_mutex == NUM_THREADS * INCREMENT_COUNT ? "CORRECT" : "INCORRECT (race condition!)");

    // --- Test WITH Mutex ---
    printf("=== WITH Mutex ===\n");
    pthread_mutex_init(&mutex, NULL); // Initialize mutex

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Expected counter: %d\n", NUM_THREADS * INCREMENT_COUNT);
    printf("Actual counter:   %d\n", counter_with_mutex);
    printf("Result: %s\n\n",
        counter_with_mutex == NUM_THREADS * INCREMENT_COUNT ? "CORRECT" : "INCORRECT");

    pthread_mutex_destroy(&mutex); // Clean up mutex

    return 0;
}

/*
 * Compile: gcc -o practical1_mutex practical1_mutex.c -lpthread
 * Run:     ./practical1_mutex
 *
 * Key Functions Used:
 *   pthread_mutex_init()    - Initialize the mutex
 *   pthread_mutex_lock()    - Acquire the lock
 *   pthread_mutex_unlock()  - Release the lock
 *   pthread_mutex_destroy() - Clean up the mutex
 */
