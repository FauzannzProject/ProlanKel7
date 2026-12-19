#include "sorting.hpp"

#include <cstddef>
#include <utility>
#include <vector>

namespace {

inline bool comesStrictlyBefore(double a, double b, bool descending) {
    return descending ? (a > b) : (a < b);
}

inline void swapElements(std::vector<double>& arr,
                         std::size_t i,
                         std::size_t j,
                         long long& steps) {
    if (i != j) {
        std::swap(arr[i], arr[j]);
        ++steps;
    }
}

inline void orderPair(std::vector<double>& arr,
                      std::size_t i,
                      std::size_t j,
                      bool descending,
                      long long& steps) {
    ++steps; // Perbandingan untuk memilih pivot median-of-three
    if (comesStrictlyBefore(arr[j], arr[i], descending)) {
        swapElements(arr, i, j, steps);
    }
}

// Gunakan median-of-three + 3-way partition + tail recursion pada partisi lebih kecil
// agar tahan terhadap stack overflow dan nilai harga duplikat pada dataset Olist.
void quickSortRange(std::vector<double>& arr,
                    std::size_t left,
                    std::size_t right,
                    bool descending,
                    long long& steps) {
    while (left < right) {
        std::size_t mid = left + (right - left) / 2;
        orderPair(arr, left, mid, descending, steps);
        orderPair(arr, left, right, descending, steps);
        orderPair(arr, mid, right, descending, steps);

        swapElements(arr, left, mid, steps);
        double pivot = arr[left];

        std::size_t lt = left;
        std::size_t gt = right;
        std::size_t i = left + 1;

        while (i <= gt) {
            ++steps; // Perbandingan arr[i] terhadap pivot
            if (arr[i] == pivot) {
                ++i;
            } else if (comesStrictlyBefore(arr[i], pivot, descending)) {
                swapElements(arr, lt, i, steps);
                ++lt;
                ++i;
            } else {
                swapElements(arr, i, gt, steps);
                --gt;
            }
        }

        std::size_t leftLen = lt - left;
        std::size_t rightLen = right - gt;

        if (leftLen < rightLen) {
            if (leftLen > 1) {
                quickSortRange(arr, left, lt - 1, descending, steps);
            }
            if (rightLen <= 1) {
                break;
            }
            left = gt + 1;
        } else {
            if (rightLen > 1) {
                quickSortRange(arr, gt + 1, right, descending, steps);
            }
            if (leftLen <= 1) {
                break;
            }
            right = lt - 1;
        }
    }
}

} // namespace

long long quickSort(std::vector<double>& arr, bool descending) {
    if (arr.size() <= 1) {
        return 0;
    }

    long long steps = 0;
    quickSortRange(arr, 0, arr.size() - 1, descending, steps);
    return steps;
}
