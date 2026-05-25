#include <iostream>
#include <fstream>
#include "reader.h"
#include "dijkstra.h"

int main() {

    adjacency_list_t list = parse_file(R"(C:\Users\Yacoub\Desktop\0.1dump\1. adam\labb1\test3\datastrukturlabb1\export)");

    // create a MapGraph object from adjacency_list
    MapGraph myGraph(list);

    // question 1: Nackstavägen (23) → Förrådet (37)
    double distance1 = dijkstra(myGraph, 23, 37);
    std::cout << "Fran Nackstavagen till Forradet:" << std::endl;
    std::cout << distance1 << " enheter" << std::endl << std::endl;

    // question 2: L319 (46) → D025 (47)
    double distance2 = dijkstra(myGraph, 46, 47);
    std::cout << "Fran L319 till D025:" << std::endl;
    std::cout << distance2 << " enheter" << std::endl << std::endl;

    // Question 3: Universitetet (20) → Bite Line Vastra (19)
    double distance3 = dijkstra(myGraph, 20, 19);
    std::cout << "Fran Universitetet till Bite Line Vastra:" << std::endl;
    std::cout << distance3 << " enheter" << std::endl;


    return 0;
}
