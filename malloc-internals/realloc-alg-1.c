#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

void* custom_malloc(size_t size) {
    return malloc(size);
}

void custom_free(void* ptr) {
    free(ptr);
}

void* custom_realloc(void* ptr, size_t old_size, size_t new_size) {
    if (ptr == NULL) {
        return custom_malloc(new_size); // realloc(NULL, new_size) is equivalent to malloc(new_size)
    }
    
    if (new_size == 0) {
        custom_free(ptr); // realloc(ptr, 0) is equivalent to free(ptr)
        return NULL;
    }

    // Check if the pointer is MMAP'd
    if (old_size > 128 * 1024) { // Assuming large allocations are MMAP'd
        // Attempt to use mremap
        void* new_ptr = mremap(ptr, old_size, new_size, MREMAP_MAYMOVE);
        if (new_ptr == MAP_FAILED) {
            // If mremap fails, fallback to malloc-copy-free
            new_ptr = custom_malloc(new_size);
            if (new_ptr) {
                memcpy(new_ptr, ptr, old_size < new_size ? old_size : new_size);
                munmap(ptr, old_size);
            }
        }
        return new_ptr;
    }

    // For arena chunks
    if (new_size < old_size) {
        // If reducing size significantly, split the chunk
        size_t diff = old_size - new_size;
        if (diff > 1024) { // Arbitrary threshold for significant reduction
            void* new_ptr = custom_malloc(new_size);
            if (new_ptr) {
                memcpy(new_ptr, ptr, new_size);
                custom_free(ptr);
                return new_ptr;
            }
        }
        return ptr; // Treat minor reductions as the same size
    } else {
        // If growing size
        void* next_chunk = (char*)ptr + old_size;
        if (next_chunk == sbrk(0) || /* check if next chunk is free */) {
            // Attempt to merge with the next chunk
            size_t total_size = old_size + /* size of next chunk */;
            if (total_size >= new_size) {
                // Merge and possibly split the chunk
                return ptr;
            }
        }

        // Allocate a new block, copy data, and free the old block
        void* new_ptr = custom_malloc(new_size);
        if (new_ptr) {
            memcpy(new_ptr, ptr, old_size);
            custom_free(ptr);
        }
        return new_ptr;
    }
}

int main() {
    size_t old_size = 64;
    size_t new_size = 128;
    void* ptr = custom_malloc(old_size);

    if (ptr) {
        printf("Allocated %zu bytes at %p\n", old_size, ptr);
        memset(ptr, 'A', old_size);

        ptr = custom_realloc(ptr, old_size, new_size);
        if (ptr) {
            printf("Reallocated to %zu bytes at %p\n", new_size, ptr);
            memset(ptr, 'B', new_size);
        }

        custom_free(ptr);
    }

    return 0;
}
