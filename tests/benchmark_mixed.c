#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include "allocator.h"

#define HEAP_SIZE (1024 * 1024)
#define SLOT_COUNT 256
#define NUM_OPERATIONS 2000

typedef struct {
    int slot;
    size_t size;
} Operation;

static uint32_t seed = 123456789;

uint32_t random_number(void) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;

    return seed;
}

// Generate the same workload for both allocators
void generate_workload(Operation operations[]) {

    seed = 123456789;

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        operations[i].slot = random_number() % SLOT_COUNT;
        operations[i].size = 16 + random_number() % 2033;
    }
}

void run_benchmark(
    const char *name,
    void *(*allocate)(size_t),
    Operation operations[]
) {
    void *blocks[SLOT_COUNT] = {NULL};

    if (heap_init(HEAP_SIZE) != 0) {
        printf("Heap initialization failed!\n");
        return;
    }

    clock_t allocation_time = 0;
    clock_t deallocation_time = 0;

    int successful_allocations = 0;
    int failed_allocations = 0;
    int total_frees = 0;

    printf("\n====================================\n");
    printf("%s - MIXED WORKLOAD\n", name);
    printf("====================================\n");

    for (int i = 0; i < NUM_OPERATIONS; i++) {

        int slot = operations[i].slot;

        if (blocks[slot] == NULL) {

            clock_t start = clock();

            blocks[slot] = allocate(operations[i].size);

            allocation_time += clock() - start;

            if (blocks[slot] != NULL) {
                successful_allocations++;
            } else {
                failed_allocations++;
            }

        } else {

            clock_t start = clock();

            my_free(blocks[slot]);

            deallocation_time += clock() - start;

            blocks[slot] = NULL;
            total_frees++;
        }
    }

    double allocation_ms =
        (double)allocation_time / CLOCKS_PER_SEC * 1000.0;

    double deallocation_ms =
        (double)deallocation_time / CLOCKS_PER_SEC * 1000.0;

    printf("Total operations: %d\n", NUM_OPERATIONS);
    printf("Successful allocations: %d\n", successful_allocations);
    printf("Failed allocations: %d\n", failed_allocations);
    printf("Deallocations: %d\n", total_frees);

    printf("Allocation time: %.4f ms\n", allocation_ms);
    printf("Deallocation time: %.4f ms\n", deallocation_ms);

    printf("\n===== FRAGMENTATION AFTER WORKLOAD =====\n");
    print_fragmentation_stats();

    // Clean up remaining allocated blocks
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (blocks[i] != NULL) {
            my_free(blocks[i]);
        }
    }

    printf("\n===== AFTER FINAL CLEANUP =====\n");
    print_fragmentation_stats();

    heap_destroy();
}

int main(void) {

    Operation operations[NUM_OPERATIONS];

    generate_workload(operations);

    printf("ALLOCCORE MIXED WORKLOAD COMPARISON\n");
    printf("Heap size: 1 MB\n");
    printf("Allocation slots: %d\n", SLOT_COUNT);
    printf("Operations: %d\n", NUM_OPERATIONS);

    run_benchmark("FIRST FIT", my_malloc, operations);

    run_benchmark("BEST FIT", my_malloc_best_fit, operations);

    return 0;
}
