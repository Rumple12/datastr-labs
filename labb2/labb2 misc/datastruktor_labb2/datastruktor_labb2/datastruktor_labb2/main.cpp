#include <iostream>
#include <vector>
#include <random>
#include "algorithm.h"
#include "Generat.h"

#include <fstream>
#include <cassert>
#include <chrono>

const int SIZE = 10'000;
const int REPETITIONS = 10;
const int SAMPLES = 10;

double average_value(const std::vector<double>& data)
{
    double sum = 0.0;
    for (double value : data)
    {
        sum += value;
    }
    return sum / data.size();
}

double std_dev(const std::vector<double>& data)
{
    double mean = average_value(data);
    double sum_squared_diff = 0.0;

    for (double value : data)
    {
        double diff = value - mean;
        sum_squared_diff += diff * diff;
    }

    double variance = sum_squared_diff / data.size();
    double standard_deviation = std::sqrt(variance);

    return standard_deviation;
}

int main()
{
   /*//test körning  algorithm
    std::vector<int> v {9,6,3,2,5,8,7,4,1,0};
    //QuickSort_median_of_3(&v, 0 , v.size() -1);
    //QuickSort(&v , 0 , v.size() -1);
    InsertionSort(&v);
    //SelectionSort(&v);
    for (int i = 0; i < v.size(); ++i) {

        std::cout<< (v)[i] << std::endl;

    }*/


    std::vector<int> data;
    std::vector<int> copy;
    std::vector<double> period(SAMPLES);

    std::string file[] = {"0_selection_sort_rand.data", "1_selection_sort_const.data", "2_selection_sort_inc.data", "3_selection_sort_dec.data", "4_insertion_sort_rand.data", "5_insertion_sort_const.data", "6_insertion_sort_inc.data", "7_insertion_sort_dec.data" , "8_quick_sort_rand.data", "9_quick_sort_const.data", "10_quick_sort_inc.data", "11_quick_sort_dec.data", "12_quick_sort_median_three_rand.data", "13_quick_sort_median_three_const.data", "14_quick_sort_median_three_inc.data", "15_quick_sort_median_three_dec.data", "16_standard_sort_rand.data", "17_standard_sort_const.data", "18_standard_sort_inc.data", "19_standard_sort_dec.data" };

    std::ofstream os(file[14], std::ios::out | std::ios::app);

    if (os.is_open())
    {
        os << "N\t" << "T[ms]\t" << "dev[ms]\t" << "Samples\n";
        std::cout << "N\t" << "T[ms]\t" << "dev[ms]\t" << "Samples\n";

        int increment = 0;
        for (int iter = 1; iter <= REPETITIONS; iter++)
        {
            increment++;
            // För varje iteration, förstora vektorn
            data.resize(SIZE * increment);
            //random(data);
            //constant(data);
            //increasing(data);
            //decreasing(data);

            for (int i = 0; i < SAMPLES; i++)
            {
                // Kopiera datasetet
                copy = data;

                auto start_time = std::chrono::high_resolution_clock::now();
                //SelectionSort(&copy);
                //InsertionSort(&copy);
                //QuickSort(&copy, 0 , copy.size() -1);
                QuickSort_median_of_3(&copy , 0 ,copy.size() -1);
                auto end_time = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(end_time - start_time);

                period[i] = duration.count();
            }

            double avg = average_value(period);
            double dev = std_dev(period);

            os << SIZE * increment << "\t" << avg << "\t" << dev << "\t" << SAMPLES << '\n';
            std::cout << SIZE * increment << "\t" << avg << "\t" << dev << "\t" << SAMPLES << '\n';
        }

        os.close();
    }

    return 0;
}
