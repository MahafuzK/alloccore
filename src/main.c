#include <stdio.h>
#include "allocator.h"

int main() {

    if (heap_init(1024 * 1024) == 0) {

        printf("Heap initialized successfully!\n");

        int *arr = (int *)my_malloc(5 * sizeof(int));


        if (arr != NULL) {
            printf("Memory allocated successfully!\n");
            printf("Address: %p\n", (void *)arr);
        }

        my_free(NULL);
printf("NULL free test passed!\n");
        my_free(arr);
        printf("Memory freed successfully!\n");
        print_free_list();

        int *arr2 = my_malloc(10 * sizeof(int));

        printf("New allocation: %p\n", (void *)arr2);
    }

    heap_destroy();

    printf("Heap destroyed!\n");

    return 0;
}