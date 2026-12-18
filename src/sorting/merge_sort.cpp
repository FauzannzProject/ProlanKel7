#include "sorting.hpp"

#include <cstddef>
#include <vector>

namespace {

inline bool comesStrictlyBefore(double a, double b, bool descending) {
    return descending ? (a > b) : (a < b);
}

void mergeRanges(std::vector<double>& arr,
                 std::vector<double>& buffer,
                 std::size_t left,
                 std::size_t mid,
                 std::size_t right,
                 bool descending,
                 long long& steps) {
    std::size_t i = left;
    std::size_t j = mid + 1;
    std::size_t k = left;

    while (i <= mid && j <= right) {
        ++steps; // Perbandingan elemen kiri dan kanan
        if (!comesStrictlyBefore(arr[j], arr[i], descending)) {
            buffer[k++] = arr[i++];
        } else {
            buffer[k++] = arr[j++];
        }
        ++steps; // Perpindahan elemen ke buffer
    }

    while (i <= mid) {
        buffer[k++] = arr[i++];
        ++steps;
    }

    while (j <= right) {
        buffer[k++] = arr[j++];
        ++steps;
    }

    for (std::size_t idx = left; idx <= right; ++idx) {
        arr[idx] = buffer[idx];
        ++steps; // Penyalinan kembali dari buffer ke array utama
    }
}

void mergeSortRange(std::vector<double>& arr,
                    std::vector<double>& buffer,
                    std::size_t left,
                    std::size_t right,
                    bool descending,
                    long long& steps) {
    if (left >= right) {
        return;
    }

    std::size_t mid = left + (right - left) / 2;
    mergeSortRange(arr, buffer, left, mid, descending, steps);
    mergeSortRange(arr, buffer, mid + 1, right, descending, steps);
    mergeRanges(arr, buffer, left, mid, right, descending, steps);
}

} // namespace

long long mergeSort(std::vector<double>& arr, bool descending) {
    if (arr.size() <= 1) {
        return 0;
    }

    long long steps = 0;
    std::vector<double> buffer(arr.size());
    mergeSortRange(arr, buffer, 0, arr.size() - 1, descending, steps);
    return steps;
}
