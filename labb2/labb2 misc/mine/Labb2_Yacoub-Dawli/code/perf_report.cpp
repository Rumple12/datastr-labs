
// perf_report.cpp
// Name: Yacoub Dawli
// Course: dt046g
// Lab: Lab 2
// Date: 2025-05-01



#include "perf_report.h"
#include "data_factory.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <cmath>

namespace {
    constexpr int kSamples = 10;
    const std::vector<int> kNs { 2000, 3000, 4000, 5000, 6000, 7000, 8000,
                                 12000, 14000, 16000, 20000, 50000 };
}

double calculate_stdev(const std::vector<double>& data, double mean) {
    double sq_sum = 0.0;
    for (double d : data) sq_sum += (d - mean) * (d - mean);
    return std::sqrt(sq_sum / data.size());
}

static std::string neat_title(const std::string& path) {
    auto pos = path.find_last_of("/\\");
    std::string fname = (pos == std::string::npos) ? path : path.substr(pos + 1);
    return fname.substr(0, fname.find_last_of('.'));
}

void measure_sort_perf(const std::string& filename,
                       void (*sort_fn)(std::vector<int>&),
                       void (*gen_fn )(int, std::vector<int>&))
{
    std::ofstream out(filename);
    std::string   head = neat_title(filename);
    out << "Sorting performance - " << head << '\n'
        << std::left << std::setw(12) << "N"
        << std::setw(12) << "T[ms]"
        << std::setw(12) << "Stdev[ms]"
        << std::setw(8)  << "Samples" << '\n';

    std::cout << "▶ Profiling " << head << '\n';

    for (int n : kNs) {
        std::vector<double> times(kSamples);

        for (int s = 0; s < kSamples; ++s) {
            std::vector<int> vec;
            gen_fn(n, vec);

            auto t0 = std::chrono::high_resolution_clock::now();
            sort_fn(vec);
            auto t1 = std::chrono::high_resolution_clock::now();

            times[s] = std::chrono::duration<double, std::milli>(t1 - t0).count();
        }

        double mean  = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
        double stdev = calculate_stdev(times, mean);

        out << std::setw(12) << n
            << std::setw(12) << mean
            << std::setw(12) << stdev
            << std::setw(8)  << kSamples << '\n';

        std::cout << "  n=" << n << " ➜ " << mean << " ms (σ=" << stdev << ")\n";
    }
}
