#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

void* thread_function(void* arg) {
    // Thread id 
    int thread_id = *(int*) arg;

    // Simulate memory allocs
    size_t sizes[] = {32, 64, 128, 256};
    void* pointers[4];

    //
    for (int i = 0; i < 4; i++) {
        pointers[i] = malloc(sizes[i]);
    }

    // Simulate work
    sleep(1);

    // Free allocated memory
    for (int i = 0; i < 4; i++) {
        free(pointers[i]);
        printf("Thread %d: Freed memory at %p\n", thread_id, pointers[i]);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        int rc = pthread_create(&threads[i], NULL, thread_function, (void*)&thread_ids[i]);
        if (rc) {
            printf("Error: Unable to create thread %d\n", i);
            exit(-1);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
