#include <stdio.h>
#include "allocator.h"

int main(void) {
    if (heap_init(1024 * 1024) != 0) {
        return 1;
    }

    void *a = my_malloc(100);
    void *b = my_malloc(200);
    void *c = my_malloc(300);
    void *d = my_malloc(400);

    printf("===== INITIAL FRAGMENTATION =====\n");
    print_fragmentation_stats();

    my_free(a);
    my_free(c);

    printf("\n===== AFTER FREEING A AND C =====\n");
    print_free_list();
    print_fragmentation_stats();

    my_free(b);
    my_free(d);

    printf("\n===== AFTER FREEING EVERYTHING =====\n");
    print_free_list();
    print_fragmentation_stats();

    heap_destroy();

    return 0;
}