/*
 * CSC 308 - Operating Systems
 * Practical Session 2: Producer-Consumer Simulation
 * Objective: Implement the Producer-Consumer problem using POSIX semaphores
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_ITEMS   10

// Circular buffer
int buffer[BUFFER_SIZE];
int in  = 0; // Producer inserts here
int out = 0; // Consumer removes here

// Semaphores
sem_t mutex;           // Binary semaphore for mutual exclusion (init = 1)
sem_t empty_slots;     // Counts empty slots in buffer   (init = N)
sem_t full_slots;      // Counts filled slots in buffer  (init = 0)

// Producer thread
void *producer(void *arg) {
    for (int item = 1; item <= NUM_ITEMS; item++) {
        sleep(1); // Simulate production time

        sem_wait(&empty_slots); // Wait if buffer is full
        sem_wait(&mutex);       // Enter critical section

        // Produce item into buffer
        buffer[in] = item;
        printf("[Producer] Produced item %d at slot %d | Buffer status: %d/%d\n",
               item, in, (in - out + BUFFER_SIZE) % BUFFER_SIZE + 1, BUFFER_SIZE);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex);       // Exit critical section
        sem_post(&full_slots);  // Signal that a new item is available
    }
    return NULL;
}

// Consumer thread
void *consumer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        sleep(2); // Consumer is slower - watch buffer fill up!

        sem_wait(&full_slots);  // Wait if buffer is empty
        sem_wait(&mutex);       // Enter critical section

        // Consume item from buffer
        int item = buffer[out];
        printf("[Consumer] Consumed item %d from slot %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex);       // Exit critical section
        sem_post(&empty_slots); // Signal that a slot is now free
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    printf("=== Producer-Consumer Simulation ===\n");
    printf("Buffer Size: %d | Items to produce: %d\n\n", BUFFER_SIZE, NUM_ITEMS);

    // Initialize semaphores
    sem_init(&mutex,       0, 1);           // Binary semaphore (mutex)
    sem_init(&empty_slots, 0, BUFFER_SIZE); // N empty slots initially
    sem_init(&full_slots,  0, 0);           // 0 full slots initially

    // Create threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for both to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Clean up semaphores
    sem_destroy(&mutex);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    printf("\nSimulation complete. No deadlocks or buffer overflows!\n");
    return 0;
}

/*
 * Compile: gcc -o practical2_producer_consumer practical2_producer_consumer.c -lpthread
 * Run:     ./practical2_producer_consumer
 *
 * Key Functions Used:
 *   sem_init()    - Initialize a semaphore
 *   sem_wait()    - Decrement semaphore (P operation / wait)
 *   sem_post()    - Increment semaphore (V operation / signal)
 *   sem_destroy() - Clean up the semaphore
 *
 * Tip: Try changing sleep() values to see different buffer filling/emptying behavior!
 */
