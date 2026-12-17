#ifndef SORTING_HPP
#define SORTING_HPP

#include <vector>

/**
 * Kontrak modul Sorting (diimplementasikan oleh Luqman di src/sorting/).
 * Setiap fungsi mengurutkan vector `arr` secara in-place dan mengembalikan
 * jumlah step (total operasi perbandingan & pertukaran/perpindahan elemen).
 *
 * @param arr        Data numerik yang akan diurutkan.
 * @param descending false = Ascending (kecil -> besar), true = Descending (besar -> kecil).
 * @return           Jumlah total step selama proses pengurutan.
 */
long long mergeSort(std::vector<double>& arr, bool descending);
long long quickSort(std::vector<double>& arr, bool descending);
long long heapSort(std::vector<double>& arr, bool descending);

#endif // SORTING_HPP
