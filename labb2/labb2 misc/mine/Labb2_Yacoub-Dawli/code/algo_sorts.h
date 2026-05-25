// algo_sorts.h
// Name: Yacoub Dawli
// Course: dt046g
// Lab: Lab 2
// Date: 2025-05-01

#ifndef COOL_SORTS_ALGO_SORTS_H
#define COOL_SORTS_ALGO_SORTS_H

#include <vector>

// ------- elementary sorts -------
void insertion_sort(std::vector<int>& vect_in);
void selection_sort(std::vector<int>& vect_in);

// ------- quick‑sort helpers -------
int  partition          (std::vector<int>& vect_in, int low, int high);
int  partition_m3       (std::vector<int>& vect_in, int low, int high, int pivot);

void r_pivot_quick_sort (std::vector<int>& vect_in, int left, int right);
void r_pivot_quick_sort_test(std::vector<int>& vect_in);

void m3_piv_quick_sort  (std::vector<int>& vect_in, int low, int high);
void med3_quick_sort_test(std::vector<int>& vect_in);

int  median_of_3(int a, int b, int c);
int  median_of_3(std::vector<int>& arr, int low, int high);

void std_sort_test(std::vector<int>& vect_in);

#endif // COOL_SORTS_ALGO_SORTS_H
