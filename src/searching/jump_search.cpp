#include "searching.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>

// Jump Search membagi data terurut menjadi blok berukuran sqrt(n), lalu mencari
// target secara linear pada blok kandidat.
SearchResult jumpSearch(const std::vector<double>& arr, double target) {
    if (arr.empty()) return {-1, 0};

    const std::size_t n = arr.size();
    const std::size_t jump = std::max<std::size_t>(1, static_cast<std::size_t>(std::sqrt(n)));
    std::size_t left = 0;
    std::size_t right = std::min(jump, n) - 1;
    long long steps = 0;

    while (true) {
        ++steps; // Perbandingan batas blok arr[right] terhadap target
        if (arr[right] >= target) break;

        left = right + 1;
        if (left >= n) return {-1, steps};
        right = std::min(left + jump, n) - 1;
    }

    for (std::size_t i = left; i <= right; ++i) {
        ++steps; // Perbandingan linear arr[i] terhadap target
        if (arr[i] == target) return {static_cast<int>(i), steps};
        if (arr[i] > target) break;
    }

    return {-1, steps};
}
