#include <benchmark/benchmark.h>
#include <vector>
#include <numeric>

int sum_low_level(const int* arr, size_t size) {
    int total = 0;
    for (size_t i = 0; i < size; ++i) {
        total += arr[i];
    }
    return total;
}

int sum_modern_cpp(const std::vector<int>& vec) {
    return std::accumulate(vec.begin(), vec.end(), 0,
                           [](auto a, auto b) { return a + b; });
}

static const std::vector<int> test_data(10'000'000, 42);

static void BM_SumLowLevel(benchmark::State& state) {
    const int* arr = test_data.data();
    size_t size = test_data.size();

    for (auto _ : state) {
        int result = sum_low_level(arr, size);

        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}

static void BM_SumModernCpp(benchmark::State& state) {
    for (auto _ : state) {
        int result = sum_modern_cpp(test_data);

        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_SumLowLevel);
BENCHMARK(BM_SumModernCpp);

BENCHMARK_MAIN();
