#include<iostream>
#include<fstream>
#include"reader.h"
#include "dijkstra.h"


int main() {

    adjacency_list_t list = parse_file(R"(C:\Users\adamr\CLionProjects\datastrukturlabb1\export)");

    double distance = dijkstra(list, 23, 37);
    std::cout << distance << std::endl;



/*
    Graph matrix(list);
    matrix.print_matrix();

    for (int i = 0; i < matrix.get_size(); i++)
    {

        std::cout << matrix.BFS(i);
    }

    for (int i = 0; i < matrix.get_size(); i++)
    {

        std::cout << matrix.DFS(i);
    }
*/
}






