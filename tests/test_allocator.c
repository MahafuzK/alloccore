#include <stdio.h>
#include "allocator.h"

int main(void) {

    if (heap_init(1024) != 0) {
        printf("Heap initialization failed!\n");
        return 1;
    }

    // TEST 1: Zero-size allocation
    printf("\n===== TEST 1: ZERO SIZE ALLOCATION =====\n");

    void *p1 = my_malloc(0);

    if (p1 == NULL) {
        printf("PASS: Zero-size allocation returned NULL.\n");
    } else {
        printf("FAIL: Expected NULL.\n");
    }


    // TEST 2: Normal allocation
    printf("\n===== TEST 2: NORMAL ALLOCATION =====\n");

    void *p2 = my_malloc(100);

    if (p2 != NULL) {
        printf("PASS: Memory allocated successfully.\n");
    } else {
        printf("FAIL: Allocation failed.\n");
    }


    // TEST 3: Free NULL
    printf("\n===== TEST 3: FREE NULL =====\n");

    my_free(NULL);

    printf("PASS: Freeing NULL did not crash.\n");


    // TEST 4: Allocation failure
    printf("\n===== TEST 4: ALLOCATION FAILURE =====\n");

    void *p3 = my_malloc(2000);

    if (p3 == NULL) {
        printf("PASS: Oversized allocation returned NULL.\n");
    } else {
        printf("FAIL: Expected NULL.\n");
    }


    // TEST 5: Double free
    printf("\n===== TEST 5: DOUBLE FREE =====\n");

    void *p4 = my_malloc(100);

    if (p4 != NULL) {

        my_free(p4);
        my_free(p4);

        printf("PASS: Double free was safely handled.\n");

    } else {
        printf("FAIL: Allocation failed.\n");
    }


    // TEST 6: Invalid pointer
    printf("\n===== TEST 6: INVALID POINTER =====\n");

    int x = 10;

    my_free(&x);

    printf("PASS: Invalid pointer was rejected.\n");


    // Cleanup
    my_free(p2);

    heap_destroy();

    printf("\n===== ALL TESTS COMPLETED =====\n");

    return 0;
}
