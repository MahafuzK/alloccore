#include <stdio.h>
#include <time.h>
#include "allocator.h"

#define HEAP_SIZE (1024 * 1024)
#define NUM_ALLOCATIONS 300

void run_benchmark(
    const char *name,
    void *(*allocate)(size_t)
) {
    void *blocks[NUM_ALLOCATIONS];

    if (heap_init(HEAP_SIZE) != 0) {
        printf("Heap initialization failed!\n");
        return;
    }

    printf("\n================================\n");
    printf("%s BENCHMARK\n", name);
    printf("================================\n");

    // Measure allocation time
    clock_t start = clock();

    int successful = 0;

    for (int i = 0; i < NUM_ALLOCATIONS; i++) {

        size_t size = (i % 10 + 1) * 16;

        blocks[i] = allocate(size);

        if (blocks[i] != NULL) {
            successful++;
        }
    }

    clock_t end = clock();

    double allocation_time =
        (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

    printf("Successful allocations: %d/%d\n",
           successful, NUM_ALLOCATIONS);

    printf("Allocation time: %.4f ms\n", allocation_time);


    // Free every alternate block
    start = clock();

    for (int i = 0; i < NUM_ALLOCATIONS; i += 2) {
        if (blocks[i] != NULL) {
            my_free(blocks[i]);
            blocks[i] = NULL;
        }
    }

    end = clock();

    double first_free_time =
        (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

    printf("\nAfter freeing alternate blocks:\n");
    print_fragmentation_stats();


    // Free the remaining blocks
    start = clock();

    for (int i = 1; i < NUM_ALLOCATIONS; i += 2) {
        if (blocks[i] != NULL) {
            my_free(blocks[i]);
            blocks[i] = NULL;
        }
    }

    end = clock();

    double second_free_time =
        (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

    printf("\nTotal deallocation time: %.4f ms\n",
           first_free_time + second_free_time);

    printf("\nAfter freeing everything:\n");
    print_fragmentation_stats();

    heap_destroy();
}

int main(void) {

    printf("ALLOCATOR PERFORMANCE COMPARISON\n");

    run_benchmark("FIRST FIT", my_malloc);

    run_benchmark("BEST FIT", my_malloc_best_fit);

    return 0;
}
