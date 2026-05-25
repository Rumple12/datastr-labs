//
// reader.h
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description:  Declares data structures and the parse_file function for building graph information from text data.
//

#ifndef DATASTRUKTURLABB1_READER_H
#define DATASTRUKTURLABB1_READER_H

#include <istream>
#include <map>
#include <vector>

// Basic type aliases
using node_id_t = int;            // Node IDs
using weight_t = double;          // Edge weight
using meta_t = std::map<node_id_t, std::string>;  // ID-to-name map

// Represents one connection in the graph
struct edge {
    node_id_t n1;
    node_id_t n2;
    weight_t weight;
    std::string description;
};

// Holds meta info + all edges
using edge_list_t = std::vector<edge>;
using adjacency_list_t = std::pair<meta_t, edge_list_t>;

// Parses file to build adjacency list
adjacency_list_t parse_file(std::string filename);

#endif //DATASTRUKTURLABB1_READER_H
