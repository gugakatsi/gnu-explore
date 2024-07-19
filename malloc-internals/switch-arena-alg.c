#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>

#define ARENA_COUNT 4 // Assume 4 arenas for simplicity

typedef struct {
    pthread_mutex_t lock;
    size_t allocated_size;
} arena_t;

arena_t arenas[ARENA_COUNT];
__thread arena_t* current_arena = &arenas[0];

void* custom_malloc(size_t size);
void custom_free(void* ptr);
void switch_arena();

void* custom_malloc(size_t size) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        pthread_mutex_lock(&current_arena->lock);
        if (current_arena->allocated_size + size < 1024 * 1024) { // Assume 1MB limit per arena
            void* ptr = malloc(size); // Simplified allocation
            if (ptr) {
                current_arena->allocated_size += size;
                pthread_mutex_unlock(&current_arena->lock);
                return ptr;
            }
        }
        pthread_mutex_unlock(&current_arena->lock);
        switch_arena(); // Switch arena if allocation failed
    }
    return NULL; // Allocation failed
}

void custom_free(void* ptr) {
    free(ptr); // Simplified free
}

void switch_arena() {
    for (int i = 0; i < ARENA_COUNT; ++i) {
        if (&arenas[i] != current_arena) {
            current_arena = &arenas[i];
            return;
        }
    }
}

void* thread_func(void* arg) {
    for (int i = 0; i < 10; ++i) {
        void* ptr = custom_malloc(128);
        if (ptr) {
            printf("Thread %ld allocated 128 bytes at %p using arena %p\n", pthread_self(), ptr, current_arena);
            custom_free(ptr);
        } else {
            printf("Thread %ld failed to allocate memory\n", pthread_self());
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[4];
    for (int i = 0; i < ARENA_COUNT; ++i) {
        pthread_mutex_init(&arenas[i].lock, NULL);
        arenas[i].allocated_size = 0;
    }

    for (int i = 0; i < 4; ++i) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    for (int i = 0; i < 4; ++i) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < ARENA_COUNT; ++i) {
        pthread_mutex_destroy(&arenas[i].lock);
    }

    return 0;
}
