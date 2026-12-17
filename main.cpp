#include <iostream>
#include <vector>

#include "benchmark.hpp"
#include "searching.hpp"
#include "sorting.hpp"

int main() {
    std::cout << "=== Benchmark Sorting & Searching - Dataset Olist (Kelompok 7) ===\n";

    // Pengecekan awal fungsi benchmark terpusat
    double elapsedMs = 0.0;
    long long dummySteps = measureExecution([]() -> long long {
        return 0;
    }, elapsedMs);

    std::cout << "Setup kontrak header & benchmark siap! (dummy steps="
              << dummySteps << ", waktu=" << elapsedMs << " ms)\n";

    // TODO (Fauzan - Langkah 3 setelah merge PR Luqman & Rakha):
    // 1. Muat dataset Olist (>= 100.000 baris) dari folder data/
    // 2. Jalankan uji Sorting: mergeSort, quickSort, heapSort (Ascending & Descending)
    // 3. Jalankan uji Searching: jumpSearch, exponentialSearch, fibonacciSearch (Best, Average, Worst)
    // 4. Ekspor seluruh hasil BenchmarkResult ke results/benchmark_results.csv

    return 0;
}
