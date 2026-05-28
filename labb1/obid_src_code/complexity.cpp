#include "complexity.h"
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>

// Calculates steps using the Fibonacci sequence
long long firesteps(int steps_remaining) {
    if (steps_remaining <= 1) return 1;
    if (steps_remaining == 2) return 2;
    
    // This branches like a tree!
    return firesteps(steps_remaining - 1) + firesteps(steps_remaining - 2);
}


// Slower: O(N^2) Selection Sort
void selection_sort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        std::swap(arr[i], arr[min_idx]);
    }
}

// Faster: O(N log_2 N) built-in sort
void fast_sort(std::vector<int>& arr) {
    std::sort(arr.begin(), arr.end());
}


void run_complexity_tests() {
    // 1. Start the clock
    auto start = std::chrono::high_resolution_clock::now();

    // 2. Run your algorithm here
    long long ways = firesteps(40); 

    // 3. Stop the clock
    auto stop = std::chrono::high_resolution_clock::now();
    
    // 4. Calculate the difference
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);

    std::cout << "Calculated ways: " << ways << "\n";
    std::cout << "Execution time: " << duration.count() << " ms\n";

    return;
}