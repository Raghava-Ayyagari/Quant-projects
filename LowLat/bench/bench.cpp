#include <benchmark/benchmark.h>
#include <pybind11/embed.h>
#include <pybind11/pybind11.h>
#include <memory>
#include "matrix.h"

namespace py = pybind11;

static void SetRate(benchmark::State &state, double n) {
    state.counters["ops/s"] = benchmark::Counter(
        2.0 * n * n * n, benchmark::Counter::kIsIterationInvariantRate);
}

static void BM_Mine(benchmark::State &state) {
    const int n = state.range(0);
    std::unique_ptr<LinAlg::Mat> A(LinAlg::Vals(n, n, 1));
    std::unique_ptr<LinAlg::Mat> B(LinAlg::Vals(n, n, 1));
    delete LinAlg::Matmul(A.get(), B.get());   // warm-up: start the thread pool

    for (auto _ : state) {
        std::unique_ptr<LinAlg::Mat> C(LinAlg::Matmul(A.get(), B.get()));
        benchmark::DoNotOptimize(C->data.data());
        benchmark::ClobberMemory();
    }
    SetRate(state, n);
}

static void BM_NumPy(benchmark::State &state, const char *dtype) {
    const int n = state.range(0);
    py::module_ np = py::module_::import("numpy");
    py::object A = np.attr("ones")(py::make_tuple(n, n), dtype);
    py::object B = np.attr("ones")(py::make_tuple(n, n), dtype);
    py::object matmul = np.attr("matmul");

    for (auto _ : state) {
        py::object C = matmul(A, B);           // C is freed each iteration
        benchmark::DoNotOptimize(C.ptr());
    }
    SetRate(state, n);
}

static void Args(benchmark::internal::Benchmark *b) {
    for (int n : {8, 16, 32, 64, 100, 128, 256, 512}) b->Arg(n);
    b->UseRealTime()->Unit(benchmark::kMicrosecond)
     ->Repetitions(10)->ReportAggregatesOnly(true);
}

BENCHMARK(BM_Mine)->Apply(Args);
BENCHMARK_CAPTURE(BM_NumPy, int32, "int32")->Apply(Args);
BENCHMARK_CAPTURE(BM_NumPy, float64, "float64")->Apply(Args);

int main(int argc, char **argv) {
    py::scoped_interpreter python;             // must outlive all Python objects
    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) return 1;
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
}
