#ifndef DOA_LABB1_READER_H
#define DOA_LABB1_READER_H

#include<istream>
#include<map>
#include<vector>

// Define types for node IDs, edge weights, and metadata
// meta_t is a map where the key is a node ID and the value is a string (e.g., a name or description of the node)
// t stands for "type"
// using is a keyword in C++ that allows us to create an alias for a type
// in this case, we are creating an alias for int called node_id_t, an alias for double called weight_t, 
// and an alias for a map of node IDs to strings called meta_t
using node_id_t = int;
using weight_t = double;
using meta_t = std::map<node_id_t, std::string>;

// Define a structure for an edge in the graph which is represented by two node IDs, 
// a weight, and a description
struct edge{
    node_id_t n1;
    node_id_t n2;
    weight_t weight;
    std::string description;
};

using edge_list_t = std::vector<edge>;

using adjacency_list_t = std::pair<meta_t, edge_list_t>;

adjacency_list_t parse_file(std::string filename);

#endif //DOA_LABB1_READER_H
