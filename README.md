# AllocCore

### A Simplified Dynamic Memory Allocator in C

AllocCore is a low-level memory management project that implements a simplified version of `malloc()` and `free()` using a manually managed heap.

Built in C using `mmap()`, the project explores how dynamic memory allocation works internally, including block management, allocation strategies, memory fragmentation, and coalescing.

The allocator provides First Fit and Best Fit allocation strategies and tracks external fragmentation to help compare their behaviour.

---

## Features

- **Custom Heap Management:** Reserves a fixed-size heap using `mmap()`.
- **First Fit Allocation:** Allocates the first suitable free memory block.
- **Best Fit Allocation:** Selects the smallest suitable free block.
- **Block Splitting:** Divides larger free blocks when allocating memory.
- **Block Coalescing:** Merges adjacent free blocks to reduce fragmentation.
- **Memory Alignment:** Aligns requested allocation sizes.
- **Pointer Validation:** Rejects invalid pointers passed to `my_free()`.
- **Fragmentation Tracking:** Reports total free memory, largest free block, free block count, and external fragmentation.
- **Performance Benchmarking:** Compares First Fit and Best Fit under different workloads.

---

## Architecture

AllocCore uses a linked list of memory blocks to manage its heap.

Each block contains:

- `size` — Size of the memory region.
- `is_free` — Indicates whether the block is available.
- `next` — Pointer to the next block.

### Memory Block Structure

```c
typedef struct Block {
    size_t size;
    int is_free;
    struct Block *next;
} Block;
```

### Allocation Flow

1. Receive a memory allocation request.
2. Align the requested size.
3. Search the linked list using the selected allocation strategy.
4. Find a suitable free block.
5. Split the block if enough space remains.
6. Mark the selected block as allocated.
7. Return the payload address.

### Deallocation Flow

1. Receive the pointer to free.
2. Validate that it matches an allocated block's payload address.
3. Mark the block as free.
4. Coalesce adjacent free blocks.
5. Update the free-list structure.

---

## Project Structure

```text
alloccore/
├── include/
│   └── allocator.h
├── src/
│   ├── allocator.c
│   ├── heap.c
│   └── main.c
├── tests/
│   ├── test_allocator.c
│   ├── benchmark.c
│   └── benchmark_mixed.c
├── .gitignore
├── Makefile
└── README.md
```

---
## Demonstration

### Project Structure
![Project Structure](screenshots/01-project-structure.png)

### Memory Allocation and Coalescing
![Allocator Demo](screenshots/02-allocator-demo-allocations.png)
![Coalescing](screenshots/03-allocator-demo-coalescing.png)

### Test Results
![Test Results](screenshots/04-test-results.png)

### Baseline Benchmark
![Baseline Benchmark](screenshots/05-baseline-benchmark.png)

### Mixed Workload Benchmark
![First Fit](screenshots/06-mixed-benchmark-first-fit.png)
![Best Fit](screenshots/07-mixed-benchmark-best-fit.png)

## Getting Started

### Requirements

- C compiler (GCC or Clang)
- macOS or another POSIX-compatible environment supporting the required `mmap()` flags
- Make (optional)

### Clone the Repository

```bash
git clone https://github.com/MahafuzK/alloccore.git
cd alloccore
```

### Build and Run

Compile the allocator demonstration:

```bash
gcc -Wall -Wextra -Iinclude src/main.c src/heap.c src/allocator.c -o allocator
./allocator
```

### Run Tests

```bash
gcc -Wall -Wextra -Iinclude tests/test_allocator.c src/heap.c src/allocator.c -o test_allocator
./test_allocator
```

### Run Benchmarks

Baseline benchmark:

```bash
gcc -Wall -Wextra -Iinclude tests/benchmark.c src/heap.c src/allocator.c -o benchmark
./benchmark
```

Mixed workload benchmark:

```bash
gcc -Wall -Wextra -Iinclude tests/benchmark_mixed.c src/heap.c src/allocator.c -o benchmark_mixed
./benchmark_mixed
```

---

## Testing

The allocator was tested against the following scenarios:

| Test | Result |
|---|---|
| Zero-size allocation | PASS |
| Normal allocation | PASS |
| Freeing NULL | PASS |
| Allocation failure | PASS |
| Double free | PASS |
| Invalid pointer rejection | PASS |

All six test scenarios passed in the recorded test run.

---

## Performance Benchmarking

Two allocation strategies were evaluated:

- First Fit
- Best Fit

### Baseline Workload

300 allocation requests using a fixed allocation-size pattern.

| Metric | First Fit | Best Fit |
|---|---:|---:|
| Successful allocations | 300 | 300 |
| Allocation time | 0.3100 ms | 0.3040 ms |
| Deallocation time | 0.6480 ms | 0.5650 ms |
| External fragmentation | 1.17% | 1.17% |

*Baseline values are from one recorded run; timings may vary between runs.*

### Mixed Workload

A deterministic workload of 2,000 operations using 256 allocation slots and varying request sizes.

| Metric | First Fit | Best Fit |
|---|---:|---:|
| Successful allocations | 1,069 | 1,069 |
| Failed allocations | 0 | 0 |
| Deallocations | 931 | 931 |
| Allocation time | 1.2540 ms | 1.4920 ms |
| Deallocation time | 2.1240 ms | 1.7030 ms |
| Free blocks after workload | 59 | 46 |
| External fragmentation | 2.64% | 2.03% |

*These are observed results from one run on the development machine, not universal performance guarantees.*

### Observations

- First Fit had lower allocation time in the mixed workload.
- Best Fit produced fewer free blocks and lower external fragmentation in that workload.
- Both strategies successfully handled all allocation requests.
- Coalescing restored the heap to a single free block after cleanup.

---

## Limitations

AllocCore is an educational allocator, not a production replacement for the standard C memory allocator.

Current limitations include:

- Fixed-size heap.
- Single-threaded allocator operations.
- No `realloc()` implementation.
- No support for multiple independent heaps.
- Pointer validation is based on matching payload addresses in the current block list and does not protect against every stale-pointer or memory-corruption scenario.
- Alignment currently uses an 8-byte alignment target and does not guarantee the full `max_align_t` alignment required by a general-purpose `malloc()` implementation.

---

## Future Improvements

- Thread-safe allocation using mutexes.
- Support for `realloc()`.
- Stronger alignment guarantees.
- More allocation strategies.
- More comprehensive stress testing.
- Benchmarking across different allocation patterns.

---

## Learning Outcomes

Through this project, I explored:

- Low-level memory management in C.
- Heap allocation using `mmap()`.
- Pointer arithmetic and memory layout.
- Linked-list-based memory management.
- Dynamic memory allocation strategies.
- Block splitting and coalescing.
- External memory fragmentation.
- Performance measurement and benchmarking.

---

## Author

**Mahafuz Rafik Khot**

GitHub: [@MahafuzK](https://github.com/MahafuzK)

---

*AllocCore — Understanding how dynamic memory allocation works under the hood.*