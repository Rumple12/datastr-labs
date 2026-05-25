

//
// dijkstra.cpp
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description:  Implements Dijkstra's algorithm to find and display the shortest path in a graph.
//


#include "dijkstra.h"
#include <vector>
#include <limits>
#include <queue>

/**
 * We'll create a small Node struct to store weight + ID for the priority queue usage.
 */
struct Node {
    double weight;
    int id;
    Node(double w, int i) : weight(w), id(i) {}
    // Compare weights to decide priority
    bool operator<(const Node &other) const {
        // Higher weight => lower priority
        return weight > other.weight;
    }
};

/**
 * dijkstra: takes a MapGraph (with adjacency matrix),
 * a start index, and end index, then returns shortest distance
 */
double dijkstra(MapGraph graph, int start, int end) {
    // Distances from start
    std::vector<double> dist(graph.adjacency.size(), std::numeric_limits<double>::infinity());
    // Track the path
    std::vector<int> prev(graph.adjacency.size(), -1);

    // Priority queue with Node
    std::priority_queue<Node> pq;
    pq.emplace(0, start);
    dist[start] = 0;

    // Main loop
    while (!pq.empty()) {
        auto [currWeight, currID] = pq.top();
        pq.pop();

        if (currID == end) break;
        if (currWeight > dist[currID]) continue;

        // Check neighbors
        for (int neigh = 0; neigh < (int) graph.adjacency[currID].size(); neigh++) {
            if (graph.adjacency[currID][neigh] < 0) continue;

            double alt = dist[currID] + graph.adjacency[currID][neigh];
            if (alt < dist[neigh]) {
                dist[neigh] = alt;
                prev[neigh] = currID;
                pq.emplace(alt, neigh);
            }
        }
    }

    // Rebuild path
    std::vector<int> path;
    int run = end;
    while (prev[run] >= 0) {
        path.push_back(run);
        run = prev[run];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());

    // Print path
    for (int val : path) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    // Return final distance
    return dist[end];
}
