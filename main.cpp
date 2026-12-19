#include <algorithm>
#include <cstddef>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "benchmark.hpp"
#include "searching.hpp"
#include "sorting.hpp"

// Membaca seluruh nilai valid pada kolom price (indeks 5) dari dataset Olist CSV.
std::vector<double> loadPrices(const std::string& path, std::size_t& skippedRows) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Dataset tidak dapat dibuka: " + path);
    }

    std::string line;
    std::getline(file, line); // Lewati baris header

    std::vector<double> prices;
    skippedRows = 0;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::stringstream row(line);
        std::string field;
        std::vector<std::string> fields;
        while (std::getline(row, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() > 5) {
            try {
                prices.push_back(std::stod(fields[5]));
            } catch (const std::exception&) {
                ++skippedRows;
            }
        } else {
            ++skippedRows;
        }
    }

    return prices;
}

// Menulis satu baris hasil benchmark terpusat ke file CSV.
void writeCsvRow(std::ofstream& output,
                 const std::string& category,
                 const BenchmarkResult& result) {
    output << category << ','
           << result.algorithm << ','
           << result.scenario << ','
           << result.dataSize << ','
           << std::fixed << std::setprecision(6) << result.durationMs << ','
           << result.steps << ','
           << std::fixed << std::setprecision(2) << result.peakMemoryKB << ','
           << result.searchIndex << '\n';
}

void printResultRow(const std::string& category, const BenchmarkResult& result) {
    std::cout << std::left << std::setw(10) << category
              << std::setw(20) << result.algorithm
              << std::setw(19) << result.scenario
              << std::right << std::setw(9) << result.dataSize
              << std::setw(13) << std::fixed << std::setprecision(6) << result.durationMs
              << std::setw(12) << result.steps
              << std::setw(14) << std::fixed << std::setprecision(2) << result.peakMemoryKB
              << std::setw(8) << result.searchIndex << '\n';
}

bool verifySorted(const std::vector<double>& arr, bool descending) {
    if (descending) {
        return std::is_sorted(arr.begin(), arr.end(), std::greater<double>{});
    }
    return std::is_sorted(arr.begin(), arr.end());
}

bool verifySearch(const std::vector<double>& arr, double target, int index, bool shouldExist) {
    if (!shouldExist) {
        return index == -1;
    }
    return index >= 0 && static_cast<std::size_t>(index) < arr.size() && arr[static_cast<std::size_t>(index)] == target;
}

int main() {
    std::cout << "=== Benchmark Sorting & Searching - Dataset Olist (Kelompok 7) ===\n";

    std::size_t skippedRows = 0;
    std::vector<double> rawData;
    try {
        rawData = loadPrices("data/olist_order_items_dataset.csv", skippedRows);
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    if (rawData.empty()) {
        std::cerr << "Data kosong.\n";
        return 1;
    }

    std::cout << "Dataset dimuat : " << rawData.size() << " baris valid"
              << " (dilewati: " << skippedRows << " baris)\n\n";

    std::ofstream output("results/benchmark_results.csv");
    if (!output) {
        std::cerr << "File hasil tidak dapat dibuat: results/benchmark_results.csv\n";
        return 1;
    }

    output << "category,algorithm,scenario,data_size,duration_ms,steps,peak_memory_kb,search_index\n";

    std::cout << std::left << std::setw(10) << "Kategori"
              << std::setw(20) << "Algoritma"
              << std::setw(19) << "Skenario"
              << std::right << std::setw(9) << "Data"
              << std::setw(13) << "Waktu(ms)"
              << std::setw(12) << "Steps"
              << std::setw(14) << "PeakMem(KB)"
              << std::setw(8) << "Index" << '\n';
    std::cout << std::string(105, '-') << '\n';

    // -------------------------------------------------------------------------
    // 1. Benchmark Sorting (Data Mentah -> Ascending & Descending + Skalabilitas)
    // -------------------------------------------------------------------------
    std::vector<std::size_t> sortSizes;
    for (std::size_t sz : {std::size_t{10000}, std::size_t{50000}, std::size_t{100000}}) {
        if (sz < rawData.size()) {
            sortSizes.push_back(sz);
        }
    }
    sortSizes.push_back(rawData.size());

    using SortFn = long long (*)(std::vector<double>&, bool);
    const std::vector<std::pair<std::string, SortFn>> sortAlgorithms = {
        {"Merge Sort", mergeSort},
        {"Quick Sort", quickSort},
        {"Heap Sort", heapSort}
    };

    const std::vector<std::pair<std::string, bool>> sortScenarios = {
        {"Ascending", false},
        {"Descending", true}
    };

    for (std::size_t sz : sortSizes) {
        const std::vector<double> baseSlice(rawData.begin(), rawData.begin() + sz);

        for (const auto& [scenarioName, descending] : sortScenarios) {
            for (const auto& [algoName, sortFn] : sortAlgorithms) {
                std::vector<double> work = baseSlice;
                BenchmarkResult res = runBenchmark(algoName, scenarioName, sz, [&]() -> long long {
                    return sortFn(work, descending);
                });

                if (!verifySorted(work, descending)) {
                    std::cerr << "ERROR: Hasil " << algoName << " (" << scenarioName
                              << ", n=" << sz << ") tidak terurut dengan benar!\n";
                    return 1;
                }

                writeCsvRow(output, "Sorting", res);
                printResultRow("Sorting", res);
            }
        }
    }

    // -------------------------------------------------------------------------
    // 2. Benchmark Searching (Data Terurut Ascending: Best, Average, Worst)
    // -------------------------------------------------------------------------
    std::vector<double> sortedData = rawData;
    std::sort(sortedData.begin(), sortedData.end());

    struct SearchScenario {
        std::string name;
        double target;
        bool shouldExist;
    };

    const std::vector<SearchScenario> searchScenarios = {
        {"Best (First)", sortedData.front(), true},
        {"Average (Middle)", sortedData[sortedData.size() / 2], true},
        {"Worst (Last)", sortedData.back(), true},
        {"Worst (Not Found)", sortedData.back() + 1.0, false}
    };

    using SearchFn = SearchResult (*)(const std::vector<double>&, double);
    const std::vector<std::pair<std::string, SearchFn>> searchAlgorithms = {
        {"Jump Search", jumpSearch},
        {"Exponential Search", exponentialSearch},
        {"Fibonacci Search", fibonacciSearch}
    };

    for (const auto& sc : searchScenarios) {
        for (const auto& [algoName, searchFn] : searchAlgorithms) {
            BenchmarkResult res = runBenchmark(algoName, sc.name, sortedData.size(), [&]() -> SearchResult {
                return searchFn(sortedData, sc.target);
            });

            if (!verifySearch(sortedData, sc.target, res.searchIndex, sc.shouldExist)) {
                std::cerr << "ERROR: Hasil " << algoName << " (" << sc.name
                          << ") tidak valid! index=" << res.searchIndex << '\n';
                return 1;
            }

            writeCsvRow(output, "Searching", res);
            printResultRow("Searching", res);
        }
    }

    output.close();
    std::cout << std::string(105, '-') << '\n';
    std::cout << "Seluruh validasi algoritma lulus.\n";
    std::cout << "Hasil tersimpan di results/benchmark_results.csv\n";
    return 0;
}
