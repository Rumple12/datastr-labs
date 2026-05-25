//
// Created by adamr on 2023-03-22.
//

#ifndef DATASTRUKTURLABB1_MATRIX_H
#define DATASTRUKTURLABB1_MATRIX_H
#include <string>
#include <vector>
#include"reader.h"
#include <istream>
#include <map>
#include <iostream>
#include <string>
#include <iomanip>

class Graph {
public:

    Graph(adjacency_list_t list);

    void print_matrix() const; // Skriver ut matrisen utan att göra ändringar i den

    bool BFS(int node);
    bool DFS(int node);

    //anropas size i main.cpp
    int get_size();

    std::vector < std::vector<double>> adj_matrix; //vector i en vector
    //noder för bfs och dfs
    std::vector<int>getneighbour(int node);



private:
    const int SIZE = 48;
    const int DEFAULT_VALUE = -1;

    std::vector<bool>visted;


};

#endif //DATASTRUKTURLABB1_MATRIX_H
