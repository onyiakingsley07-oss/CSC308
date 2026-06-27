#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 50
#define ITERATIONS 10000

int counter_without_mutex = 0;
int counter_with_mutex = 0;
pthread_mutex_t mutex;

// Thread function without mutex protection
void* increment_without_mutex(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        counter_without_mutex++;
    }
    return NULL;
}

// Thread function with mutex protection
void* increment_with_mutex(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&mutex);   // Lock before modifying
        counter_with_mutex++;
        pthread_mutex_unlock(&mutex); // Unlock after modifying
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // --- TEST 1: WITHOUT MUTEX ---
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // --- TEST 2: WITH MUTEX ---
    pthread_mutex_init(&mutex, NULL); // Initialize mutex
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&mutex);    // Destroy mutex

    // --- RESULTS ---
    int expected_outcome = NUM_THREADS * ITERATIONS;
    printf("Expected Counter Value: %d\n", expected_outcome);
    printf("Result WITHOUT Mutex:   %d (Likely incorrect due to race conditions)\n", counter_without_mutex);
    printf("Result WITH Mutex:      %d (Correct)\n", counter_with_mutex);

    return 0;
}