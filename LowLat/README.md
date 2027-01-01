# Cache-Aware Matrix Multiplication in C++

An `int32` matrix multiplication kernel written to explore low-latency design: memory access order, SIMD and multithreading, measured against NumPy.

## Design

- **Cache-aware traversal.** The loops run in i-k-j order, so the right-hand matrix and the output are read and written contiguously. Matrices are flat, row-major arrays.
- **4-way unrolling.** Four rows of `B` are combined per pass, so each output row is loaded and stored about a quarter as often.
- **SIMD.** `#pragma omp simd` and `__restrict` help the compiler vectorise the inner loop.
- **Multithreading.** OpenMP splits the work by output row with static scheduling. Each row has exactly one writer, so no locks or atomics are needed. Threads start only when `m1 * m2 * n2 > 100000`.

## Results

Median time per multiply for square matrices (values are approximate, read from the plot).

| n | This kernel | NumPy float64 | NumPy int32 |
|---|---|---|---|
| 64 | 5.4 µs | 19 µs | 210 µs |
| 128 | 26 µs | 117 µs | 3.1 ms |
| 256 | 190 µs | 820 µs | 25 ms |
| 512 | 2.5 ms | 6.5 ms | 320 ms |

![Benchmark results](benchmark.png)

An earlier version took about 3.4 ms at n = 256 and 27 ms at n = 512, so the current one is roughly 10x faster at those sizes.

### Reading the comparison

- NumPy does not use BLAS for integer matrices, so the `int32` line is a weak baseline.
- The `float64` line is a different workload: its elements are twice as wide, so each SIMD register holds half as many.
- The results do not show that this kernel is faster than an optimised BLAS library on equal terms. A `float32` version compared with NumPy `float32`, at the same thread count, would be a closer test.

## Benchmarking

Timing started with a hand-written `std::chrono` harness (`test.cpp`). Threading made its results noisy, so the comparison moved to Google Benchmark, reporting the median and standard deviation.

## Build

A suggested build for the hand-written harness (requires `matrix.h`):

```bash
mkdir -p build
g++ -O3 -march=native -fopenmp test.cpp matrix.cpp -o build/LinAlg
./build/LinAlg 1 30 1 200 10   # mode, N, lo, hi, repeats
```

## Skills demonstrated

- **C++:** pointer arithmetic, `__restrict`, `std::vector`, namespaces
- **Performance engineering:** cache locality, loop ordering, loop unrolling, SIMD vectorisation
- **Parallel programming:** OpenMP, data-race-free work partitioning, parallelism thresholds
- **Benchmarking:** Google Benchmark, warm-up runs, median and variance, NumPy baselines
- **Analysis:** Python, Jupyter, pandas, Matplotlib

## Limitations and next steps

- No cache blocking (tiling) yet. Throughput drops at n = 512, possibly because the data no longer fits in the faster cache levels.
- Each call allocates and zeroes a new output matrix. A caller-provided buffer would avoid this.
- Only throughput-style timing is measured. Tail latency (p99) is not.
- CPU model, core count and thread count should be recorded with the results.
