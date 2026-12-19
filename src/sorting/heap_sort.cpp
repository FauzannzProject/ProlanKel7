#include "sorting.hpp"

#include <cstddef>
#include <utility>
#include <vector>

namespace {

inline bool shouldSwapParentChild(double parentVal, double childVal, bool descending) {
    // Ascending memakai max-heap (child > parent), Descending memakai min-heap (child < parent).
    return descending ? (childVal < parentVal) : (childVal > parentVal);
}

void siftDown(std::vector<double>& arr,
              std::size_t start,
              std::size_t heapSize,
              bool descending,
              long long& steps) {
    std::size_t root = start;

    while (true) {
        std::size_t left = 2 * root + 1;
        if (left >= heapSize) {
            break;
        }

        std::size_t best = root;
        ++steps; // Perbandingan node dengan anak kiri
        if (shouldSwapParentChild(arr[best], arr[left], descending)) {
            best = left;
        }

        std::size_t right = left + 1;
        if (right < heapSize) {
            ++steps; // Perbandingan pemenang sementara dengan anak kanan
            if (shouldSwapParentChild(arr[best], arr[right], descending)) {
                best = right;
            }
        }

        if (best == root) {
            break;
        }

        std::swap(arr[root], arr[best]);
        ++steps; // Pertukaran parent dan child
        root = best;
    }
}

} // namespace

long long heapSort(std::vector<double>& arr, bool descending) {
    std::size_t n = arr.size();
    if (n <= 1) {
        return 0;
    }

    long long steps = 0;

    for (std::size_t i = n / 2; i > 0; --i) {
        siftDown(arr, i - 1, n, descending, steps);
    }

    for (std::size_t end = n - 1; end > 0; --end) {
        std::swap(arr[0], arr[end]);
        ++steps; // Ekstraksi elemen root ke posisi akhir terurut
        siftDown(arr, 0, end, descending, steps);
    }

    return steps;
}
