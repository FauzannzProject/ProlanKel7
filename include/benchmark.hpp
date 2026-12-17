#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <chrono>
#include <cstddef>
#include <string>
#include <utility>

/**
 * Hasil pengukuran performa terpusat.
 */
struct BenchmarkResult {
    std::string algorithm;
    std::string scenario;
    std::size_t dataSize = 0;
    double durationMs = 0.0;      // Waktu eksekusi dalam milidetik (ms)
    long long steps = 0;          // Jumlah step (perbandingan / swap)
    double peakMemoryKB = 0.0;    // Penggunaan memori puncak (KB)
    int searchIndex = -1;         // Khusus searching (-1 jika tidak ditemukan atau mode sorting)
};

/**
 * Mengambil penggunaan memori puncak proses saat ini dalam KB.
 * TODO (Luqman): Implementasikan pengukuran peak memory untuk Windows/Linux
 * agar terintegrasi dengan fungsi benchmark terpusat di bawah.
 */
inline double getPeakMemoryKB() {
    return 0.0;
}

/**
 * Fungsi pengukur waktu terpusat menggunakan std::chrono::high_resolution_clock.
 * Dipakai untuk mengukur fungsi sorting maupun searching secara seragam.
 *
 * @tparam Func  Callable yang mengembalikan jumlah step (long long) atau SearchResult.
 * @param fn     Fungsi algoritma yang dijalankan.
 * @param outMs  Referensi output durasi eksekusi dalam milidetik (ms).
 * @return       Nilai kembalian asli dari `fn()`.
 */
template <typename Func>
auto measureExecution(Func&& fn, double& outMs) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = std::forward<Func>(fn)();
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;
    outMs = elapsed.count();
    return result;
}

#endif // BENCHMARK_HPP
