#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Number of threads to create
#define NUM_THREADS 4

// Simulate thread-local cache (tcache)
#define TCACHE_MAX_BINS 64
#define TCACHE_MAX_COUNT 7

typedef struct tcache_entry {
    struct tcache_entry* next;
} tcache_entry;

typedef struct {
    tcache_entry* bins[TCACHE_MAX_BINS];
    int counts[TCACHE_MAX_BINS];
} tcache_t;

pthread_key_t tcache_key;
pthread_once_t tcache_once_control = PTHREAD_ONCE_INIT;

// Function to initialize tcache
void tcache_init(void) {
    tcache_t* tcache = (tcache_t*)malloc(sizeof(tcache_t));
    for (int i = 0; i < TCACHE_MAX_BINS; i++) {
        tcache->bins[i] = NULL;
        tcache->counts[i] = 0;
    }
    pthread_setspecific(tcache_key, tcache);
}

// Function to allocate memory using tcache
void* tcache_malloc(size_t size) {
    tcache_t* tcache = (tcache_t*)pthread_getspecific(tcache_key);
    int bin_index = size / 8;
    if (bin_index >= TCACHE_MAX_BINS) {
        return malloc(size); // Fallback to normal malloc for large sizes
    }

    if (tcache->counts[bin_index] > 0) {
        tcache_entry* entry = tcache->bins[bin_index];
        tcache->bins[bin_index] = entry->next;
        tcache->counts[bin_index]--;
        return entry;
    }

    return malloc(size); // Fallback to normal malloc if tcache bin is empty
}

// Function to free memory using tcache
void tcache_free(void* ptr, size_t size) {
    tcache_t* tcache = (tcache_t*)pthread_getspecific(tcache_key);
    int bin_index = size / 8;
    if (bin_index >= TCACHE_MAX_BINS) {
        free(ptr); // Fallback to normal free for large sizes
        return;
    }

    if (tcache->counts[bin_index] < TCACHE_MAX_COUNT) {
        tcache_entry* entry = (tcache_entry*)ptr;
        entry->next = tcache->bins[bin_index];
        tcache->bins[bin_index] = entry;
        tcache->counts[bin_index]++;
        return;
    }

    free(ptr); // Fallback to normal free if tcache bin is full
}

// Thread function to simulate memory allocations and deallocations
void* thread_function(void* arg) {
    int thread_id = *(int*)arg;

    // Initialize tcache for this thread
    pthread_once(&tcache_once_control, tcache_init);

    // Simulate memory allocations
    size_t sizes[] = {32, 64, 128, 256};
    void* pointers[4];

    for (int i = 0; i < 4; i++) {
        pointers[i] = tcache_malloc(sizes[i]);
        printf("Thread %d: Allocated %zu bytes at %p\n", thread_id, sizes[i], pointers[i]);
    }

    // Simulate work
    sleep(1);

    // Free allocated memory
    for (int i = 0; i < 4; i++) {
        tcache_free(pointers[i], sizes[i]);
        printf("Thread %d: Freed memory at %p\n", thread_id, pointers[i]);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize pthread key for tcache
    pthread_key_create(&tcache_key, free);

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

    // Destroy pthread key
    pthread_key_delete(tcache_key);

    return 0;
}
