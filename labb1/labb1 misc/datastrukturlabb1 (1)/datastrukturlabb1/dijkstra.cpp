//
// Created by adamr on 2023-03-27.
//

#include "dijkstra.h"
#include <vector>
#include<limits>
#include <queue>

using namespace std;

// Skapa en struct kallad Node som innehåller två medlemmar: en double som heter weight och en int som heter id.
struct Node {
    double weight;
    int id;
    Node(double nodeWeight, int nodeID) : weight(nodeWeight), id(nodeID) {}
    //Här definieras en överlagrad operator "<" (mindre än) för att jämföra objekt av typen "Node".
    // Den tar en referens till ett "Node"-objekt med namnet "other"
    bool operator<(const Node& other) const {
        //I operatorn "<" jämförs vikten av två "Node"-objekt.
        // Den returnerar "true" om vikten av det nuvarande objektet är större än vikten av "other"-objektet
        return weight > other.weight;
    }
};

// Definiera funktionen dijkstra som tar in tre argument: en Graph som representerar grafen, en int som representerar startnoden
// och en int som representerar slutnoden. Returnera en double som är den kortaste vägen från start till slut
double dijkstra(Graph graph, int start, int end) {
    //dist innehåller avståndet från startnoden till varje nod i grafen
    std::vector<double> dist(graph.adj_matrix.size(), std::numeric_limits<double>::infinity());
    //prev innehåller den föregående noden i den kortaste vägen från start till varje nod
    std::vector<int> prev(graph.adj_matrix.size(), -1);
    //Skapa en prioritetskö som innehåller noder som ska bearbetas i den ordning som ger kortast avstånd från startnoden.
    std::priority_queue<Node> pq;
    // Lägg in startnoden i prioritetskön med en vikt på 0.
    pq.emplace(0, start);
    //Sätt avståndet till startnoden till 0.
    dist[start] = 0;

    // Loopa tills prioritetskön är tom.
    while (!pq.empty()) {
        auto [weight, start_node] = pq.top();
        pq.pop();
        if (start_node == end) break;
        if (weight > dist[start_node]) continue;
        // Loopa genom alla grannar till noden neighbour_node.
        for (int neighbour_node = 0; neighbour_node < graph.adj_matrix.size(); neighbour_node++) {
            //vi kollar om det finns en väg mellan start_node och neighbour_node
            if (graph.adj_matrix[start_node][neighbour_node] < 0) continue;
            //plusar ihop kanterna tills vi hittar den kortaste vägen
            double alt = dist[start_node] + graph.adj_matrix[start_node][neighbour_node];

            if (alt < dist[neighbour_node]) {
                dist[neighbour_node] = alt; //uppdatera avståndet till grannnoden till alt
                prev[neighbour_node] = start_node; //sätt föregående nod för grannnoden till att vara startnoden
                pq.emplace(alt, neighbour_node);
            }
        }
    }
    //Skapa en vektor path som innehåller den kortaste vägen från start till slut
    std::vector<int> path;
    int start_node = end;
    while (prev[start_node] >= 0) { // Loopa tills det inte finns fler föregående noder
        path.push_back(start_node);// Lägg till startnoden i sökvägen
        start_node = prev[start_node];// Uppdatera startnoden till att vara föregående nod
    }
    path.push_back(start);// Lägg till startnoden i sökvägen
    std::reverse(path.begin(), path.end()); // Vänd på ordningen av noderna i sökvägen
    for (int i : path) { // Skriv ut noderna i sökvägen
        std::cout << i << ' ';
    }
    std::cout << '\n';
    return dist[end];// Returnera avstånd till slutnoden
}

