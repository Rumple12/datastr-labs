//
// graphutils.h
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description: Declares the MapGraph class for creating an adjacency matrix and checking connectivity using BFS and DFS.
//

#ifndef DATASTRUKTURLABB1_GRAPHUTILS_H
#define DATASTRUKTURLABB1_GRAPHUTILS_H

#include <string>
#include <vector>
#include <iostream>
#include <map>
#include "reader.h"

/**
 * Class that constructs an adjacency matrix from adjacency_list_t
 * and provides BFS/DFS checks.
 */
class MapGraph {
public:
    // Build the matrix in the constructor
    MapGraph(adjacency_list_t sourceData);

    // Print out the matrix (for debugging)
    void showMatrix() const;

    // BFS & DFS for connectivity
    bool BFSCheck(int startNode);
    bool DFSCheck(int startNode);

    // Return the size of adjacency
    int matrixSize() const;

    // The adjacency matrix
    std::vector<std::vector<double>> adjacency;

    // Collect neighbors from a given node index
    std::vector<int> collectNeighbors(int nodeIndex);

private:
    const int CAPACITY = 48;      // was SIZE
    const int NO_LINK = -1;       // was DEFAULT_VALUE

    std::vector<bool> visitedNodes;
};

#endif //DATASTRUKTURLABB1_GRAPHUTILS_H
