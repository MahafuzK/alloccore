#include <stdio.h>
#include <stdint.h>
#include "allocator.h"

int main(void) {

    if (heap_init(1024 * 1024) != 0) {
        printf("Heap initialization failed!\n");
        return 1;
    }

    printf("\n===== ALLOCCORE: MEMORY ALLOCATOR DEMO =====\n");

    // Initial heap
    printf("\n===== INITIAL HEAP =====\n");
    print_free_list();

    // Allocate three blocks
    printf("\n===== FIRST FIT ALLOCATIONS =====\n");

    void *a = my_malloc(100);
    void *b = my_malloc(200);
    void *c = my_malloc(300);

    printf("Block A: %p\n", a);
    printf("Block B: %p\n", b);
    printf("Block C: %p\n", c);

    // Check alignment
    printf("\n===== ALIGNMENT CHECK =====\n");

    printf("A remainder: %zu\n", (size_t)((uintptr_t)a % 8));
    printf("B remainder: %zu\n", (size_t)((uintptr_t)b % 8));
    printf("C remainder: %zu\n", (size_t)((uintptr_t)c % 8));

    // Show heap after allocations
    printf("\n===== HEAP AFTER ALLOCATION =====\n");
    print_free_list();

    // Free selected blocks
    printf("\n===== FREE BLOCK A AND C =====\n");

    my_free(a);
    my_free(c);

    print_free_list();
    print_fragmentation_stats();

    // Free everything
    printf("\n===== FREE ALL BLOCKS =====\n");

    my_free(b);

    print_free_list();
    print_fragmentation_stats();

    heap_destroy();

    return 0;
}
