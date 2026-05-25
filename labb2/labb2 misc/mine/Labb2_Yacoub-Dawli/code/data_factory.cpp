// data_factory.cpp
// Name: Yacoub Dawli
// Course: dt046g
// Lab: Lab 2
// Date: 2025-05-01

#include "data_factory.h"
#include <random>

void rand_gen_in_vect(int n, std::vector<int>& v) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, n);
    v.reserve(n);
    for (int i = 0; i < n; ++i) v.push_back(dist(gen));
}

void monot_incr_gen_in_vect(int n, std::vector<int>& v) {
    v.reserve(n);
    for (int i = 0; i < n; ++i) v.push_back(i);
}

void monot_decr_gen_in_vect(int n, std::vector<int>& v) {
    v.reserve(n);
    for (int i = n; i > 0; --i) v.push_back(i);
}

void const_gen_in_vect(int n, std::vector<int>& v) {
    v.assign(n, 0);
}
