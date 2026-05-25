//
// graphutils.cpp
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description:   Builds and manages an adjacency matrix representation of a graph, and provides BFS/DFS functionality.
//


#include "graphutils.h"
#include <queue>
#include <stack>
#include <iostream>

//Constructor: create a 48x48 matrix, fill with NO_LINK, then place edges.

MapGraph::MapGraph(adjacency_list_t sourceData) {
    // Setup adjacency with CAPACITY x CAPACITY of -1
    std::vector<std::vector<double>> tempMatrix(CAPACITY, std::vector<double>(CAPACITY, NO_LINK));
    adjacency = tempMatrix;

    // Populate edges from adjacency_list
    for (auto &ed : sourceData.second) {
        adjacency[ed.n1][ed.n2] = ed.weight;
    }
}


// Show matrix row by row (optional debugging).
void MapGraph::showMatrix() const {
    for (int row = 0; row < adjacency.size(); row++) {
        std::cout << std::endl;
        for (int col = 0; col < adjacency[row].size(); col++) {
            std::cout << adjacency[row][col] << "  ";
        }
    }
    std::cout << std::endl;
}

//BFSCheck: breadth-first search from 'startNode', returns true if all visited.

bool MapGraph::BFSCheck(int startNode) {
    visitedNodes.assign(CAPACITY, false);
    std::queue<int> toVisit;
    toVisit.push(startNode);

    while (!toVisit.empty()) {
        int current = toVisit.front();
        toVisit.pop();

        visitedNodes[current] = true;
        std::vector<int> neigh = collectNeighbors(current);

        // Debug print
        std::cout << current << std::endl;

        for (int n : neigh) {
            if (n >= 0 && n < (int) visitedNodes.size() && !visitedNodes[n]) {
                toVisit.push(n);
            }
        }
    }

    // Check if there's any unvisited node
    for (bool wasVisited : visitedNodes) {
        if (!wasVisited) {
            return false;
        }
    }
    return true;
}

 // DFSCheck: depth-first search from 'startNode', returns true if all visited.

bool MapGraph::DFSCheck(int startNode) {
    visitedNodes.assign(CAPACITY, false);
    std::stack<int> s;
    s.push(startNode);

    while (!s.empty()) {
        int currTop = s.top();
        s.pop();

        visitedNodes[currTop] = true;
        std::vector<int> neighbors = collectNeighbors(currTop);

        for (int next : neighbors) {
            if (!visitedNodes[next]) {
                s.push(next);
            }
        }
    }

    for (bool wasVisited : visitedNodes) {
        if (!wasVisited) {
            return false;
        }
    }
    return true;
}

//matrixSize: returns how many rows are in the adjacency matrix.
int MapGraph::matrixSize() const {
    return adjacency.size();
}

// collectNeighbors: gather all directly connected nodes for BFS/DFS usage.

std::vector<int> MapGraph::collectNeighbors(int nodeIndex) {
    std::vector<int> result;
    for (int i = 0; i < (int) adjacency[nodeIndex].size(); i++) {
        if (adjacency[nodeIndex][i] != NO_LINK) {
            result.push_back(i);
        }
    }
    return result;
}
