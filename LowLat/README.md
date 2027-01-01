# Matrix Multiplication Kernel in C++

An `float64` matrix multiplication kernel written to explore low-latency design: memory access order, SIMD and multithreading, measured against NumPy.
I have been using numpy for some time and have always been interested on how fast numpy vectorises things,and I wanted to explore low latency programming in c++,so that was the first benchmark I chose,implementing matrix operations in cpp comparable to numpy.

## Design
Matrices are stored as structs with rows,cols and a single linear array of data,for C=A@B
Version 1:
- **Cache-aware traversal.** :
--Cache misses were analysed using perf 
--For A[i][j] A[i][j]*B[j][k] is added to C[i][k] so the first version traverses through elements of A row wise and for each element traverses through row j of B and C.
- **Multi Threading**:
--We use multi threading where each row is processed by its own thread,as C[i][j] is only modified in run of ith row of A,threads execute without data race and without need of locks.

I built a harness for testing using chrono library for measurement ,the measurements showed noise due to the multi threading, so I also used Google Benchmark
Version2:
- Version2 only uses multithreading for large enough matrices.It also uses vectorisation where instead of individual elements of A it takes 4 at a time uses SIMD instructions,it required modifying the code and using const int and restricted pointers.

Version3:
Version3 I modified to have 64bit float matrices to have a fairer comparision, and also unrolled i loop to have cache blocking improving further performance.


## Device specs
Run on (16 X 3100 MHz CPU s)
CPU Caches:
  L1 Data 32 KiB (x8)
  L1 Instruction 32 KiB (x8)
  L2 Unified 512 KiB (x8)
  L3 Unified 16384 KiB (x1)
Load Average: 4.41, 5.86, 7.27


## Results

Median time per multiply for square matrices (values are approximate, read from the plot).

| n | This kernel | NumPy float64 |
|---|---|---|
| 64 | 5.4 µs | 19 µs | 
| 128 | 26 µs | 117 µs |
| 256 | 190 µs | 820 µs | 
| 512 | 2.5 ms | 6.5 ms | 

![Benchmark results](src/benchmark.png)

An earlier version took about 3.4 ms at n = 256 and 27 ms at n = 512, so the current one is roughly 10x faster at those sizes.


## Techniques Used

- **C++:** pointer arithmetic, `__restrict`, `std::vector`, namespaces
- **Performance engineering:** cache locality, loop ordering, loop unrolling, SIMD vectorisation
- **Parallel programming:** OpenMP, data-race-free work partitioning, parallelism thresholds
- **Benchmarking:** Google Benchmark, warm-up runs, median and variance, NumPy baselines
- **Analysis:** Python, Jupyter, pandas, Matplotlib

## Limitations and next steps

-Further optimisation techniques and deeper analysis of cache hits for more novel techniques can be done
-More functions similar to numpy can be implemented
-The performance is limited to systems supported multi threading and tested only on the device with specs listed
