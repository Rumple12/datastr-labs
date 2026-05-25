#include <iostream>
#include <iomanip>
#include "vector"
#include "Data_generator.h"
#include "Timer.h"

int main() {
    srand(time(NULL));

    auto primes = [](int N) {std::vector<int>* data = primeNumbers(N); return data; };

    int start = 0;
    int end = 100'000'000;
    int increment = 10'000'000;


    time_all(primes, start, end, increment);



    return 0;
}

