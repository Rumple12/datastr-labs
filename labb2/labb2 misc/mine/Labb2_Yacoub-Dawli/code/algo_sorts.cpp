// algo_sorts.cpp
// Name: Yacoub Dawli
// Course: dt046g
// Lab: Lab 2
// Date: 2025-05-01

#include "algo_sorts.h"
#include <algorithm>

// ───────────────── insertion sort ─────────────────
void insertion_sort(std::vector<int>& v) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        int cur = v[i];
        std::size_t j = i;
        while (j > 0 && v[j - 1] > cur) {
            v[j] = v[j - 1];
            --j;
        }
        v[j] = cur;
    }
}

// ───────────────── selection sort ─────────────────
void selection_sort(std::vector<int>& v) {
    for (std::size_t i = 0; i + 1 < v.size(); ++i) {
        std::size_t min_idx = i;
        for (std::size_t j = i + 1; j < v.size(); ++j)
            if (v[j] < v[min_idx]) min_idx = j;
        std::swap(v[i], v[min_idx]);
    }
}

// ───────────────── classic right‑pivot quick sort ─────────────────
int partition(std::vector<int>& v, int low, int high) {
    int pivot = v[high];
    int i = low - 1;
    for (int j = low; j < high; ++j)
        if (v[j] <= pivot) std::swap(v[++i], v[j]);
    std::swap(v[i + 1], v[high]);
    return i + 1;
}

void r_pivot_quick_sort(std::vector<int>& v, int left, int right) {
    if (left < right) {
        int p = partition(v, left, right);
        r_pivot_quick_sort(v, left, p - 1);
        r_pivot_quick_sort(v, p + 1, right);
    }
}

void r_pivot_quick_sort_test(std::vector<int>& v) { r_pivot_quick_sort(v, 0, int(v.size()) - 1); }

// ───────────────── median‑of‑three quick sort ─────────────────
int median_of_3(int a, int b, int c) { return (a < b) ? ((b < c) ? b : (a < c ? c : a))
                                                      : ((a < c) ? a : (b < c ? c : b)); }

int median_of_3(std::vector<int>& v, int l, int h) {
    int m = l + (h - l) / 2;
    return median_of_3(v[l], v[m], v[h]);
}

int partition_m3(std::vector<int>& v, int low, int high, int pivot) {
    int i = low - 1, j = high + 1;
    while (true) {
        while (v[++i] < pivot);
        while (v[--j] > pivot);
        if (i >= j) return j;
        std::swap(v[i], v[j]);
    }
}

void m3_piv_quick_sort(std::vector<int>& v, int l, int h) {
    if (l < h) {
        int pivot = median_of_3(v, l, h);
        int p     = partition_m3(v, l, h, pivot);
        m3_piv_quick_sort(v, l, p);
        m3_piv_quick_sort(v, p + 1, h);
    }
}

void med3_quick_sort_test(std::vector<int>& v) { m3_piv_quick_sort(v, 0, int(v.size()) - 1); }

// ───────────────── std::sort baseline ─────────────────
void std_sort_test(std::vector<int>& v) { std::sort(v.begin(), v.end()); }
