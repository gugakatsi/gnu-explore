#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

void print_chunk_info(void* ptr) {
    // Allign pointer to chunk, (required by glibc)
    uintptr_t *chunk = (uintptr_t *) ptr - 1;

    // Retrieve size and flags
    size_t chunk_size = *chunk & ~0x07; // Clear the 3 LSBs for flags
    int a_flag = (*chunk & 0x04) >> 2;
    int m_flag = (*chunk & 0x02) >> 1;
    int p_flag = *chunk * 0x01;

    printf("Chunk at %p\n", chunk);
    printf("  Size: %zu bytes\n", chunk_size);
    printf("  Flags: A=%d M=%d P=%d\n", a_flag, m_flag, p_flag);
    printf("--------------\n");
}

int main() {
    size_t size1 = 32;
    void* ptr1 = malloc(size1);
    printf("Allocated %zu bytes at %p\n", size1, ptr1);
    print_chunk_info(ptr1);

    // Allocate more memory
    size_t size2 = 64;
    void* ptr2 = malloc(size2);
    printf("Allocated %zu bytes at %p\n", size2, ptr2);
    print_chunk_info(ptr2);

    // Free the first block of memory
    free(ptr1);
    printf("Freed memory at %p\n", ptr1);
    print_chunk_info(ptr1);

    // Allocate another block of memory
    size_t size3 = 48;
    void* ptr3 = malloc(size3);
    printf("Allocated %zu bytes at %p\n", size3, ptr3);
    print_chunk_info(ptr3);

    // Free the second and third blocks of memory
    free(ptr2);
    printf("Freed memory at %p\n", ptr2);
    print_chunk_info(ptr2);

    free(ptr3);
    printf("Freed memory at %p\n", ptr3);
    print_chunk_info(ptr3);

    // mmap example
    size_t size4 = 128;
    void* ptr4 = mmap(NULL, size4, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr4 == 0) {
        perror("mmap");
        return 1;
    }
    printf("Allocated %zu bytes using mmap at %p\n", size4, ptr4);

    // To simulate a chunk for mmap, we manually set the flags
    // BUGGGGY !
    uintptr_t* mmap_chunk = (uintptr_t*) ptr4;
    *mmap_chunk = size4 | 0x02; // Set the M flag

    print_chunk_info(ptr4);

    if (munmap(ptr4, size4) != 0) {
        perror("munmap");
        return 1;
    }
    printf("Freed mmap memory at %p\n", ptr4);

    return 0;
}