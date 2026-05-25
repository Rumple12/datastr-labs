//
// Created by adamr on 2023-03-22.
//
#include<iostream>
#include<queue>
#include"Matrix.h"
#include<stack>



Graph::Graph(adjacency_list_t list) {
    // Vector i vector
    std::vector<std::vector<double>> empty_matrix(SIZE, std::vector<double>(SIZE, DEFAULT_VALUE));
    adj_matrix = empty_matrix;

    // I loopen läser jag in noderna och vikterna mellan noderna från indatat.
    // Jag placerar sedan vikten i rätt plats i matrisen.
    for (auto& edge : list.second) {
        adj_matrix[edge.n1][edge.n2] = edge.weight;
    }
}

//printa matrix i main.cpp
void Graph::print_matrix() const {   //const den ska inte ändra nåt i matrix
    for (int rad =0; rad < adj_matrix.size(); rad++)
    {
        std::cout << '\n';
        for (int kolumn= 0; kolumn< adj_matrix.size(); kolumn++)
        {
            std::cout << adj_matrix[rad][kolumn] << "  ";
        }
    }
}



bool Graph::BFS(int node)
{	//q är obsökte noder
    //size för visted
    visted.assign(SIZE, 0);
    std::queue<int> q;
    q.push(node);



    while (!q.empty())
    {
        //läser node längst fram i kön q=kön
        int current = q.front();
        q.pop();

        // markerar som besökt , c nuvarande node
        visted[current] = true;

        //lagrar alla grannar i den till nuvarande node
        std::vector<int> neighbours = getneighbour(current);
        std::cout << current <<std::endl;
        //i = node i kö vi hämtar alla grannar current
        for (int i : neighbours)
        {

            if (i >= 0 && i < visted.size() && !visted[i])
            {
                q.push(i);
            }
        }
    }
    //kontrollerar om alla noder är besökta
    for (bool control : visted)
    {
        if (!control)
        {
            return false;
        }


    }
    return true;
}
//hämta storlek
int Graph::get_size()
{
    return adj_matrix.size();
}


bool Graph::DFS(int node)
{
    visted.assign(SIZE, 0);
    std::stack<int> s;
    s.push(node);

    while (!s.empty())
    {
        int current = s.top();
        s.pop();

        visted[current] = true;
        std::vector<int> neighbours = getneighbour(current);

        for  (int neighbour : neighbours)
        {
            if (!visted[neighbour])
            {
                s.push(neighbour);
            }
        }

    }

    for (bool control : visted)
    {
        if (!control)
        {
            return false;
        }
    }

    return true;
}



//hämta alla grannar för dfs och bfs
std::vector<int> Graph::getneighbour(int node)
{
    std::vector<int>neighbours;

    for (int i = 0; i < adj_matrix[node].size(); i++)
    {
        if (adj_matrix[node][i] != DEFAULT_VALUE)
        {
            neighbours.push_back(i);
        }
    }
    return neighbours;
}