#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "benchmark.hpp"
#include "searching.hpp"
#include "sorting.hpp"

// Membaca kolom price dari CSV dan membatasi data yang dipakai benchmark.
std::vector<double> loadPrices(const std::string& path, std::size_t maxRows) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Dataset tidak dapat dibuka: " + path);
    std::string line;
    std::getline(file, line);
    std::vector<double> prices;
    prices.reserve(maxRows);
    while (prices.size() < maxRows && std::getline(file, line)) {
        std::stringstream row(line);
        std::string field;
        std::vector<std::string> fields;
        while (std::getline(row, field, ',')) fields.push_back(field);
        if (fields.size() > 5) {
            try { prices.push_back(std::stod(fields[5])); }
            catch (const std::exception&) { /* Lewati price tidak valid. */ }
        }
    }
    return prices;
}

// Menulis ringkasan algoritma, skenario, jumlah langkah, dan indeks hasil ke CSV.
void writeResult(std::ofstream& output, const std::string& algorithm,
                 const std::string& scenario, std::size_t dataSize,
                 const SearchResult& result, double durationMs) {
    output << algorithm << ',' << scenario << ',' << dataSize << ','
           << std::fixed << std::setprecision(6) << durationMs << ','
           << result.steps << ',' << result.index << '\n';
}

int main() {
    std::cout << "=== Benchmark Searching - Dataset Olist (Kelompok 7) ===\n";
    // Searching membutuhkan data terurut agar ketiga algoritma valid.
    auto data = loadPrices("data/olist_order_items_dataset.csv", 100000);
    std::sort(data.begin(), data.end());
    if (data.empty()) { std::cerr << "Data kosong.\n"; return 1; }

    std::ofstream output("results/benchmark_results.csv");
    if (!output) { std::cerr << "File hasil tidak dapat dibuat.\n"; return 1; }
    output << "algorithm,scenario,data_size,duration_ms,steps,search_index\n";

    // Target dipilih dari posisi awal, tengah, dan akhir data terurut.
    const std::vector<std::pair<std::string, double>> scenarios = {
        {"Best", data.front()},
        {"Average", data[data.size() / 2]},
        {"Worst", data.back()}
    };
    for (const auto& [scenario, target] : scenarios) {
        double elapsedMs = 0.0;
        auto result = measureExecution([&] { return jumpSearch(data, target); }, elapsedMs);
        writeResult(output, "Jump Search", scenario, data.size(), result, elapsedMs);
        result = measureExecution([&] { return exponentialSearch(data, target); }, elapsedMs);
        writeResult(output, "Exponential Search", scenario, data.size(), result, elapsedMs);
        result = measureExecution([&] { return fibonacciSearch(data, target); }, elapsedMs);
        writeResult(output, "Fibonacci Search", scenario, data.size(), result, elapsedMs);
    }
    std::cout << "Data digunakan: " << data.size() << " baris\n";
    std::cout << "Hasil tersimpan di results/benchmark_results.csv\n";
    return 0;
}
