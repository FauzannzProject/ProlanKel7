#include "searching.hpp"

#include <algorithm>
#include <cstddef>

// Fibonacci Search mempersempit rentang pencarian menggunakan bilangan Fibonacci
// pada data yang sudah terurut Ascending.
SearchResult fibonacciSearch(const std::vector<double>& arr, double target) {
    const std::size_t n = arr.size();
    if (n == 0) return {-1, 0};

    std::size_t fibMm2 = 0;
    std::size_t fibMm1 = 1;
    std::size_t fibM = 1;
    while (fibM < n) {
        fibMm2 = fibMm1;
        fibMm1 = fibM;
        fibM = fibMm2 + fibMm1;
    }

    std::size_t offset = 0;
    long long steps = 0;
    while (fibM > 1) {
        const std::size_t index = std::min(offset + fibMm2, n - 1);
        ++steps; // Perbandingan arr[index] terhadap target
        if (arr[index] < target) {
            fibM = fibMm1;
            fibMm1 = fibMm2;
            fibMm2 = fibM - fibMm1;
            offset = index + 1;
        } else if (arr[index] > target) {
            fibM = fibMm2;
            fibMm1 -= fibMm2;
            fibMm2 = fibM - fibMm1;
        } else {
            return {static_cast<int>(index), steps};
        }
    }

    if (fibMm1 != 0 && offset < n) {
        ++steps; // Pemeriksaan elemen terakhir yang tersisa
        if (arr[offset] == target) return {static_cast<int>(offset), steps};
    }

    return {-1, steps};
}
