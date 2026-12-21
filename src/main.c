#include <stdio.h>
#include <stdint.h>
#include "allocator.h"

int main(void) {
    // 1. Initialize heap
    if (heap_init(1024 * 1024) != 0) {
        printf("Heap initialization failed!\n");
        return 1;
    }

    printf("===== INITIAL HEAP =====\n");
    print_free_list();

    // 2. Allocate memory
    printf("\n===== ALLOCATIONS =====\n");

    void *p1 = my_malloc(5);
    void *p2 = my_malloc(10);
    void *p3 = my_malloc(17);

    printf("p1: %p\n", p1);
    printf("p2: %p\n", p2);
    printf("p3: %p\n", p3);

    // 3. Check alignment
    printf("\n===== ALIGNMENT CHECK =====\n");

    printf("p1 remainder: %zu\n", (size_t)((uintptr_t)p1 % 8));
    printf("p2 remainder: %zu\n", (size_t)((uintptr_t)p2 % 8));
    printf("p3 remainder: %zu\n", (size_t)((uintptr_t)p3 % 8));

    // 4. Display heap after allocation
    printf("\n===== HEAP AFTER ALLOCATION =====\n");
    print_free_list();

    // 5. Free memory
    printf("\n===== FREE p2 =====\n");
    my_free(p2);
    print_free_list();

    // 6. Free remaining blocks
    printf("\n===== FREE ALL =====\n");
    my_free(p1);
    my_free(p3);
    print_free_list();

    // 7. Destroy heap
    heap_destroy();

    return 0;
}