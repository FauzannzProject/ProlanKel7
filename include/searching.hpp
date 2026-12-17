#ifndef SEARCHING_HPP
#define SEARCHING_HPP

#include <vector>

/**
 * Hasil eksekusi algoritma Searching.
 */
struct SearchResult {
    int index;        // Indeks elemen ditemukan, atau -1 jika tidak ada
    long long steps;  // Jumlah perbandingan elemen yang dilakukan
};

/**
 * Kontrak modul Searching (diimplementasikan oleh Rakha di src/searching/).
 * Prasyarat: `arr` harus sudah dalam kondisi terurut Ascending.
 *
 * @param arr    Data numerik terurut Ascending.
 * @param target Nilai yang dicari.
 * @return       SearchResult berisi index hasil dan jumlah step.
 */
SearchResult jumpSearch(const std::vector<double>& arr, double target);
SearchResult exponentialSearch(const std::vector<double>& arr, double target);
SearchResult fibonacciSearch(const std::vector<double>& arr, double target);

#endif // SEARCHING_HPP
