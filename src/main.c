#include <stdio.h>
#include "allocator.h"

int main() {

    if (heap_init(1024 * 1024) != 0) {
        printf("Heap initialization failed!\n");
        return 1;
    }

    printf("Heap initialized successfully!\n\n");

    // Allocate two blocks
    int *arr1 = (int *)my_malloc(20);
    int *arr2 = (int *)my_malloc(40);

    printf("First allocation:  %p\n", (void *)arr1);
    printf("Second allocation: %p\n", (void *)arr2);

    printf("\nBefore freeing:\n");
    print_free_list();

    // Free both blocks
    my_free(arr1);
    // my_free(arr2);

    printf("\nAfter freeing and coalescing:\n");
    print_free_list();

    heap_destroy();

    printf("\nHeap destroyed!\n");

    return 0;
}