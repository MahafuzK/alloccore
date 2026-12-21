#include <stdio.h>
#include "allocator.h"

int main() {

    if (heap_init(1024 * 1024) == 0) {

        printf("Heap initialized successfully!\n");

        print_heap_info();
    }

    print_free_list();
    
    heap_destroy();

    printf("Heap destroyed!\n");

    return 0;
}