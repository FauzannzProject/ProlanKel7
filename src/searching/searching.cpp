#include "searching.hpp"

#include <algorithm>
#include <cmath>

// Jump Search membagi data menjadi blok berukuran sqrt(n), lalu mencari
// target secara linear hanya pada blok yang mungkin berisi target.
SearchResult jumpSearch(const std::vector<double>& arr, double target) {
    if (arr.empty()) return {-1, 0};

    const std::size_t n = arr.size();
    const std::size_t jump = std::max<std::size_t>(1, static_cast<std::size_t>(std::sqrt(n)));
    std::size_t left = 0;
    std::size_t right = std::min(jump, n) - 1;
    long long steps = 0;

    while (arr[right] < target) {
        ++steps;
        left = right + 1;
        if (left >= n) return {-1, steps};
        right = std::min(left + jump, n) - 1;
    }

    for (std::size_t i = left; i <= right; ++i) {
        ++steps;
        if (arr[i] == target) return {static_cast<int>(i), steps};
        if (arr[i] > target) break;
    }
    return {-1, steps};
}

// Exponential Search memperluas batas pencarian secara kelipatan dua,
// lalu menggunakan binary search pada rentang yang sudah ditemukan.
SearchResult exponentialSearch(const std::vector<double>& arr, double target) {
    if (arr.empty()) return {-1, 0};

    long long steps = 1;
    if (arr[0] == target) return {0, steps};
    if (arr[0] > target) return {-1, steps};

    std::size_t bound = 1;
    while (bound < arr.size() && arr[bound] < target) {
        ++steps;
        bound *= 2;
    }

    std::size_t left = bound / 2;
    std::size_t right = std::min(bound, arr.size() - 1);
    while (left <= right) {
        const std::size_t mid = left + (right - left) / 2;
        ++steps;
        if (arr[mid] == target) return {static_cast<int>(mid), steps};
        if (arr[mid] < target) left = mid + 1;
        else {
            if (mid == 0) break;
            right = mid - 1;
        }
    }
    return {-1, steps};
}

// Fibonacci Search mempersempit rentang menggunakan bilangan Fibonacci
// sehingga pencarian tetap dilakukan pada data yang sudah terurut.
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
        ++steps;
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
        ++steps;
        if (arr[offset] == target) return {static_cast<int>(offset), steps};
    }
    return {-1, steps};
}
