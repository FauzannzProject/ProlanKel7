#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <chrono>
#include <cstddef>
#include <string>
#include <type_traits>
#include <utility>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#elif defined(__linux__)
#include <sys/resource.h>
#endif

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
 * Mendukung Windows (PeakWorkingSetSize) dan Linux (ru_maxrss).
 */
inline double getPeakMemoryKB() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS pmc{};
    if (K32GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return static_cast<double>(pmc.PeakWorkingSetSize) / 1024.0;
    }
    return 0.0;
#elif defined(__linux__)
    struct rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        return static_cast<double>(usage.ru_maxrss);
    }
    return 0.0;
#else
    return 0.0;
#endif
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

/**
 * Overload pengukur performa terpusat yang mencatat waktu eksekusi (ms)
 * sekaligus penggunaan memori puncak proses (KB).
 */
template <typename Func>
auto measureExecution(Func&& fn, double& outMs, double& outPeakMemoryKB) {
    auto result = measureExecution(std::forward<Func>(fn), outMs);
    outPeakMemoryKB = getPeakMemoryKB();
    return result;
}

/**
 * Menjalankan fungsi sorting atau searching lalu membungkus hasilnya ke BenchmarkResult.
 * Kompatibel dengan kembalian bertipe integral (sorting) maupun struct {index, steps} (searching).
 */
template <typename Func>
BenchmarkResult runBenchmark(const std::string& algorithm,
                             const std::string& scenario,
                             std::size_t dataSize,
                             Func&& fn) {
    BenchmarkResult res;
    res.algorithm = algorithm;
    res.scenario = scenario;
    res.dataSize = dataSize;

    auto rawResult = measureExecution(std::forward<Func>(fn), res.durationMs, res.peakMemoryKB);
    using ResultT = std::decay_t<decltype(rawResult)>;
    if constexpr (std::is_integral_v<ResultT>) {
        res.steps = static_cast<long long>(rawResult);
        res.searchIndex = -1;
    } else {
        res.steps = rawResult.steps;
        res.searchIndex = rawResult.index;
    }
    return res;
}

#endif // BENCHMARK_HPP
