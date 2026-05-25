//
// reader.cpp
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description:  Reads and interprets lines from a text file to build a list of edges and meta information (node names)
//


#include "reader.h"
#include <fstream>
#include <string>

// We categorize each line in the input stream as one of these tokens.
enum token {
    COMMENT,   // Lines that start with #
    META,      // Lines that start with M
    EDGE,      // Everything else assumed to be an edge
    END_OF_FILE // No more data to read
};



// Check the first character of the line to figure out which token type it is
token get_line_type(std::istream& is) {
    switch (is.peek()) {
        case std::istream::traits_type::eof():
            return END_OF_FILE;
        case '#':
            return COMMENT;
        case 'M':
            return META;
    };

    // If it's none of the above, we treat it like an edge line
    return EDGE;
}

// Global storage for node metadata (ID to Name)
meta_t meta;

// Read a single edge from the stream, which contains two node IDs, a weight, and a description
edge read_edge(std::istream& is) {
    edge e;
    is >> e.n1 >> e.n2 >> e.weight;   // Node IDs and weight
    std::getline(is, e.description);  // Remaining text on that line is the description
    return e;
}

// Read meta info from a line that starts with 'M', storing the node's name under its ID
void read_meta(std::istream& is) {
    char discard;
    node_id_t vertex_id;
    std::string name;
    is >> discard >> vertex_id;       // Skip M char, read the node ID
    std::getline(is, name);          // Read the rest of the line as the name
    meta[vertex_id] = name;          // Store in our global meta map
}

// Parse the entire file, line by line, creating a list of edges and a map of ID-to-name
adjacency_list_t parse_file(std::string filename) {
    std::ifstream in(filename);
    token l;
    edge_list_t edge_list;

    // Keep reading lines until we hit the end of file
    while ((l = get_line_type(in)) != END_OF_FILE) {
        edge e;
        switch (l) {
            case token::EDGE:
                // If its an edge line, read it and add it to our edge list
                e = read_edge(in);
                edge_list.push_back(e);
                break;
            case token::META:
                // If its a meta line, process that to read the node name
                read_meta(in);
                break;
            default:
                // If its a comment, or anything else we skip, just read and discard the line
                std::string comment;
                std::getline(in, comment);
        }
    }
    // Return the pair: meta map and the list of edges
    return adjacency_list_t{ meta, edge_list };
}
