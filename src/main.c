#include <stdio.h>
#include "allocator.h"

int main() {

    if (heap_init(1024 * 1024) != 0) {
        printf("Heap initialization failed!\n");
        return 1;
    }

    printf("Heap initialized successfully!\n\n");

    // First allocation: 20 bytes
    int *arr1 = (int *)my_malloc(5 * sizeof(int));

    // Second allocation: 40 bytes
    int *arr2 = (int *)my_malloc(10 * sizeof(int));

    printf("First allocation:  %p\n", (void *)arr1);
    printf("Second allocation: %p\n", (void *)arr2);

    my_free(arr1);

    printf("\nAfter freeing arr1:\n");
    print_free_list();

    printf("\nFree List / Block Information:\n");
    print_free_list();

    heap_destroy();

    printf("\nHeap destroyed!\n");

    return 0;
}