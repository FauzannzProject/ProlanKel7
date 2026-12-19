#include "searching.hpp"

#include <algorithm>
#include <cstddef>

// Exponential Search memperluas batas pencarian secara kelipatan dua,
// lalu menjalankan binary search pada rentang kandidat.
SearchResult exponentialSearch(const std::vector<double>& arr, double target) {
    if (arr.empty()) return {-1, 0};

    long long steps = 0;
    ++steps; // Perbandingan elemen pertama arr[0] terhadap target
    if (arr[0] == target) return {0, steps};
    if (arr[0] > target) return {-1, steps};

    std::size_t bound = 1;
    while (bound < arr.size()) {
        ++steps; // Perbandingan batas eksponensial arr[bound] terhadap target
        if (arr[bound] >= target) break;
        bound *= 2;
    }

    std::size_t left = bound / 2;
    std::size_t right = std::min(bound, arr.size() - 1);
    while (left <= right) {
        const std::size_t mid = left + (right - left) / 2;
        ++steps; // Perbandingan binary search arr[mid] terhadap target
        if (arr[mid] == target) return {static_cast<int>(mid), steps};
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            if (mid == 0) break;
            right = mid - 1;
        }
    }

    return {-1, steps};
}
