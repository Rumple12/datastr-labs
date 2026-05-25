# Labb1 Redovisning Survival Guide

## What The Labb Is About

This labb is about graphs.

A graph has:

- vertices/nodes: places on the map.
- edges: roads between places.
- weights: distances on the roads.

The program must read a graph, check if it is connected with DFS and BFS, and calculate shortest paths with Dijkstra.

## Data Structure / Algorithm Used

Selected code uses:

- an edge list for the graph data,
- a stack for DFS,
- a queue for BFS,
- a priority queue for Dijkstra,
- a distance vector for shortest known distances,
- a previous-node vector for reconstructing paths.

Important caveat:

- The instruction screenshot says adjacency matrix. Amar's selected code does not use a true matrix. It uses an edge list. The graph tips PDF says list and matrix are both possible, but be ready to explain this.

## Why It Works

Parsing works because every line type has a simple rule:

- `#` is a comment.
- `M` is metadata for a node.
- numbers are edge data.

DFS works because:

- It starts at one node.
- It follows outgoing edges.
- It marks every node it can reach.
- If some node is not marked, that node was not reachable.

BFS works for the same reachability question, but with a queue instead of a stack.

Dijkstra works because:

- All edge weights are non-negative.
- The algorithm always continues from the closest known unhandled node.
- Once the closest node is handled, its shortest distance is final.
- Updating neighbors gradually spreads the shortest distances through the graph.

## Complexity In Beginner Language

Let:

- `V` = number of nodes.
- `E` = number of edges.

In Amar's code:

- DFS/BFS are simple but scan the edge list repeatedly. Think roughly `V * E`.
- Dijkstra also scans edges repeatedly and uses a priority queue. It is fine for this small graph but not the most optimized version.

Beginner sentence to say:

> This implementation prioritizes understandable code over maximum performance. For the small labb graph that is okay. A more optimized version would store direct neighbors for each node.

## 10 Likely Teacher Questions And Short Answers

1. What is the graph in this labb?

Answer: A map where places are nodes and roads are weighted directed edges.

2. What does the weight mean?

Answer: The distance or cost of taking that edge.

3. What is DFS used for here?

Answer: To check which nodes are reachable from a start node.

4. What is BFS used for here?

Answer: Also to check reachability, but with a queue and breadth-first order.

5. Is BFS used for shortest path here?

Answer: No, because the graph has weighted edges. Dijkstra is used for weighted shortest paths.

6. Why is the graph not connected?

Answer: Node `19` has an outgoing edge to `3`, but no incoming reverse edge from `3` to `19`, so it is not reachable from node `0`.

7. How would you correct that?

Answer: Add the reverse edge `3 19 92.03 [Stangd pizzeria]` if the road should be two-way.

8. What does `dist` do in Dijkstra?

Answer: It stores the best known distance from the start node to each node.

9. What does `prev` do?

Answer: It stores the previous node in the shortest path so the route can be rebuilt.

10. What is one weakness of this code?

Answer: It uses an edge list and scans all edges often. That is easy to understand but not the fastest.

## Common Mistakes To Avoid

- Do not say DFS or BFS finds the weighted shortest path. It does not here.
- Do not forget that the graph is directed.
- Do not ignore node `19`; it is the key graph problem.
- Do not claim Amar's code uses an adjacency matrix. It uses an edge list.
- Do not say the third question is fully correct without mentioning the direction issue.
- Do not confuse node `23` and node `24` for Nackstavagen. Amar uses node `24`.
- Do not explain Dijkstra as "trying every path." It updates best known distances.
- Do not forget that Dijkstra requires non-negative weights.

## Parts Of The Code To Understand Deeply

1. `parse_file`

You must understand how text becomes graph data.

2. `dfs`

You must understand stack, visited vector, and outgoing edges.

3. `bfs`

You must understand queue, visited vector, and why the result can check connectedness.

4. `is_graph_connected`

You must understand that one unvisited node means not connected from the start node.

5. `dijkstras`

You must understand `dist`, priority queue, and edge relaxation.

6. `dijkstras_path`

You must understand how `prev` lets the program rebuild the path.

7. Node `19`

You must understand why Bite Line West is special in the input graph.

## Short Oral Version

> The program reads a directed weighted graph from a file. It stores node names and edge data. DFS and BFS start at node 0 and mark all reachable nodes. Both show that node 19 is not reachable, because the graph has an edge from 19 to 3 but no reverse edge from 3 to 19. Dijkstra is then used for shortest weighted paths. It keeps the best known distance to every node and uses a priority queue to continue with the closest node first. The code is easy to understand because each algorithm is in its own function, but it uses an edge list instead of a true adjacency matrix.

## One-Day Study Plan

1. Learn the assignment requirements.
2. Read `main.cpp`.
3. Understand the input format in `edges.txt`.
4. Read `reader.cpp`.
5. Trace DFS on paper with 4 nodes.
6. Trace BFS on paper with 4 nodes.
7. Run the program and explain node `19`.
8. Trace Dijkstra with `dist` and `prev`.
9. Memorize the caveats: edge list, node `19`, reversed third question.
10. Practice the short oral version.

