#include <stdio.h>
#include "allocator.h"

int main(void) {
    heap_init(1024 * 1024);

    void *a = my_malloc(100);
    void *b = my_malloc(200);
    void *c = my_malloc(300);

    my_free(a);
    my_free(c);

    printf("===== FREE LIST BEFORE BEST FIT =====\n");
    print_free_list();

    void *d = my_malloc_best_fit(250);

    printf("\nBest Fit allocated address: %p\n", d);

    printf("\n===== FREE LIST AFTER BEST FIT =====\n");
    print_free_list();

    heap_destroy();
    return 0;
}