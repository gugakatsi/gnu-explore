#include <assert.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// TODO 1: malloc is supposed to return a pointer 
//          “which is suitably aligned for any built-in type”. 
//          Does our malloc do that? If so, why? If not, fix the alignment. 
//          Note that “any built-in type” is basically up to 8 bytes for 
//          C because SSE/AVX types aren't built-in types.
// TODO 2:
//         Our malloc is really wasteful if we try to re-use an existing 
//          block and we don't need all of the space. Implement a function that 
//          will split up blocks so that they use the minimum amount of space necessary
// TODO 3:
//         After doing 2, if we call malloc and free lots of times with 
//          random sizes, we'll end up with a bunch of small blocks that 
//          can only be re-used when we ask for small amounts of space. 
//          Implement a mechanism to merge adjacent free blocks together 
//          so that any consecutive free blocks will get merged into a single block.

struct block_meta {
    size_t size;
    struct block_meta *next;
    int free;
    int magic; // for debug only
};

#define META_SIZE sizeof(struct block_meta)

void *global_base = NULL; // Header for LinkedList

struct block_meta *find_free_block(struct block_meta **last, size_t size) {
    struct block_meta *current = global_base;
    while (current && !(current->free && current->size >= size)) {
        *last = current;
        current = current->next;
    }
    return current;
}

struct block_meta *request_space(struct block_meta* last, size_t size) {
    struct block_meta *block;
    block = sbrk(0);
    void *request = sbrk(size + META_SIZE);
    assert((void*)block == request); // Not thread safe
    if (request == (void*) -1) {
        return NULL; // sbrk failed
    }   
    
    if (last) {
        last->next = block;
    }
    block->size = size;
    block->next = NULL;
    block->free = 0;
    block->magic = 0x12345678;
    return block;
}

void *malloc(size_t size) {
    struct block_meta *block;

    if (size <= 0) {
        return NULL;
    }

    if (!global_base) { // Very first time call
        block = request_space(NULL, size);
        if (!block) {
            return NULL;
        }
        global_base = block;
    } else {
        struct block_meta *last = global_base;
        block = find_free_block(&last, size);
        if (!block) { // Failed to find free block in LL
            block = request_space(last, size);
            if (!block) {
                return NULL;
            }
        } else {
            block->free = 0;
            block->magic = 0x77777777;
        }
    }

    return (block+1);
}

struct block_meta *get_block_ptr(void *ptr) {
    return (struct block_meta*)ptr - 1;
}

void free(void *ptr) {
    if (!ptr) {
        return;
    }

    struct block_meta* block_ptr = get_block_ptr(ptr);
    assert(block_ptr->free == 0);
    assert(block_ptr->magic == 0x77777777 || block_ptr->magic == 0x12345678);
    block_ptr->free = 1;
    block_ptr->magic = 0x55555555;
}

void *realloc(void *ptr, size_t size) {
    if (!ptr) {
        return malloc(size);
    }

    struct block_meta* block_ptr = get_block_ptr(ptr);
    if (block_ptr->size >= size) {
        return ptr;
    }

    // Really alloc cause bigger and copy data
    void *new_ptr;
    new_ptr = malloc(size);
    if (!new_ptr) {
        return NULL;
    }
    memcpy(new_ptr, ptr, block_ptr->size);
    free(ptr);
    return new_ptr;
}

void *calloc(size_t nelem, size_t elsize) {
    size_t size = nelem * elsize; // TODO check for overflow
    void *ptr = malloc(size);
    memset(ptr, 0, size);
    return ptr;
}


