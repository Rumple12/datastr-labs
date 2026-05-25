// perf_report.h
// Name: Yacoub Dawli
// Course: dt046g
// Lab: Lab 2
// Date: 2025-05-01


#ifndef COOL_SORTS_PERF_REPORT_H
#define COOL_SORTS_PERF_REPORT_H

#include <string>
#include <vector>

double calculate_stdev(const std::vector<double>& data, double mean);

void measure_sort_perf(const std::string& filename,
                       void (*sorting_func)(std::vector<int>&),
                       void (*gen_func)(int, std::vector<int>&));

#endif // COOL_SORTS_PERF_REPORT_H
