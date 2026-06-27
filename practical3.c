#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_CONCURRENT_ACCESS 3

sem_t counting_semaphore;

void* access_resource(void* arg) {
    int thread_id = *((int*)arg);

    printf("Thread %d: Waiting for access to resource...\n", thread_id);
    
    // Decrease semaphore (blocks if value is 0)
    sem_wait(&counting_semaphore); 
    
    printf("Thread %d: Acquired resource! Working...\n", thread_id);
    sleep(3); // Simulate work taking place
    
    printf("Thread %d: Finished. Releasing resource.\n", thread_id);
    
    // Increase semaphore (frees up a spot for waiting threads)
    sem_post(&counting_semaphore); 
    
    free(arg);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Initialize counting semaphore to allow 3 threads simultaneously
    sem_init(&counting_semaphore, 0, MAX_CONCURRENT_ACCESS);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&threads[i], NULL, access_resource, (void*)id);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    sem_destroy(&counting_semaphore);
    return 0;
}