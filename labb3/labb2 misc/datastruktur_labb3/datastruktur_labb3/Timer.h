//
// Created by adamr on 2023-05-17.
//

#ifndef DATASTRUKTUR_LABB3_TIMER_H
#define DATASTRUKTUR_LABB3_TIMER_H
#include <cmath>
#include <algorithm>
#include <string>
#include <chrono>
#include <iostream>
#include <fstream>
#include <cmath>
#include "Data_generator.h"
#include "algoritmer.h"
#include "output.h"
/// <summary>
/// Get time for all sorting algoritms
/// </summary>
/// <param name="generate_data_funk">function to use when generating data to sort</param>
/// <param name="start">start of vector</param>
/// <param name="end">end of vector</param>
/// <param name="increment">number of elements to add for each loop</param>
void time_all(std::vector<int>* (*generate_data_funk)(int size), int start, int end, int increment);

/// <summary>
/// Get times for a given sorting algoritm and generate output
/// </summary>
/// <param name="sort_funk">function to use when sorting</param>
/// <param name="vector">vector with values to sort</param>
/// <param name="save_data">string with filename to use as output</param>
void time_calculation(void(*sort_funk)(std::vector<int>*, int), std::vector<int>* container, std::string fileName);

/// <summary>
/// Get time for a given sorting algoritm and vector with generated data
/// </summary>
/// <param name="sort">sorting function to use</param>
/// <param name="vector">vector with generated values</param>
/// <returns>time taken to sort vector</returns>
float time(void(*sort)(std::vector<int>*, int), std::vector<int>* vector, std::string fileName);
#endif //DATASTRUKTUR_LABB3_TIMER_H
