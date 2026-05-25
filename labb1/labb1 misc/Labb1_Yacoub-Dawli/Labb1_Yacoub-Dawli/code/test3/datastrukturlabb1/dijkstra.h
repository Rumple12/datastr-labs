

//
// dijkstra.h
// Yacoub Dawli
// Course: DT064g
// Lab: Lab 1
// Date: 2025-04-09
// Description:  Declares the function for running Dijkstra's algorithm to compute the shortest path.
//



#ifndef DATASTRUKTURLABB1_DIJKSTRA_H
#define DATASTRUKTURLABB1_DIJKSTRA_H

#include "dijkstra.h"     // This is a bit unusual but we'll keep it to match original
#include <iostream>
#include <queue>
#include <stack>
#include <limits>
#include <algorithm>
#include "graphutils.h"   // reference the new file name

double dijkstra(MapGraph graph, int start, int end);

#endif //DATASTRUKTURLABB1_DIJKSTRA_H
