//
// Created by adamr on 2023-05-17.
//


#include "Timer.h"
#include <iostream>


void time_all(std::vector<int>* (*generate_data_funk)(int size), int start, int end, int increment)
{
    std::vector<std::string> fileNames = { "sequential_search.data", "binary_search.data", "binary_search_tree.data", "hash_table.data"};
    clearFiles(fileNames);
    auto seq = [](std::vector<int>* vector, int key) {sequential_search(vector, key); };
    auto bin = [](std::vector<int>* vector, int key) {binary_search(vector, 0, vector->size()-1, key); };
    auto binTree = [](std::vector<int>* vector, int key) {binary_tree_search(binarySearchTree(vector, 0, vector->size()-1), key); };
    auto hash = [](std::vector<int>* vector,int key) {hash_table_search(hashTable(vector), key); };

    for (int N = start; N <= end; N += increment)
    {
        auto container = generate_data_funk(N);
        time_calculation(seq, container, fileNames[0]);
        time_calculation(bin, container, fileNames[1]);
        time_calculation(binTree, container, fileNames[2]);
        time_calculation(hash, container, fileNames[3]);
        delete container;
    }
}

void time_calculation(void(*search_func)(std::vector<int>*, int), std::vector<int>* container, std::string fileName)
{
    double samples = 50;
    double squareTime = 0;
    double totalTime = 0;
    double avgTime;
    double stdDev;
    double dif_time;

    for (int i = 0; i < samples; i++)
    {
        auto current_time = time(search_func, container, fileName);
        totalTime += current_time;
        squareTime += pow(current_time, 2);
    }

    avgTime = totalTime / samples;
    dif_time = pow(totalTime, 2) / samples;
    stdDev = sqrt((squareTime - dif_time) / (samples - 1));


    std::string output = std::to_string(container->size()) + "\t" + std::to_string(avgTime) + "\t" + std::to_string(stdDev) + "\t" + std::to_string(samples) + "\n";
    write(fileName, output);
}
float time(void(*search)(std::vector<int>*, int), std::vector<int>* vector, std::string fileName)
{
    Node* rootContainer;
    std::vector<HashNode*>* hashContainer;
    std::chrono::duration<double, std::micro> time(0);
    int random = rand();
    if (fileName == "binTreeSearch.data") {
        rootContainer = binarySearchTree(vector, 0, vector->size() - 1);
        auto start = std::chrono::steady_clock::now();
        binary_tree_search(rootContainer, random);
        auto end = std::chrono::steady_clock::now();
        time += (end - start);
    }
    else if (fileName == "hashSearch.data") {
        hashContainer = hashTable(vector);
        auto start = std::chrono::steady_clock::now();
        hash_table_search(hashContainer, random);
        auto end = std::chrono::steady_clock::now();
        time += (end - start);
    }
    else {
        auto start = std::chrono::steady_clock::now();
        search(vector, random);
        auto end = std::chrono::steady_clock::now();
        time += (end - start);
    }
    return time.count();
}
