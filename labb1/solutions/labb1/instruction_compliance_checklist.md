# Labb1 Instruction Compliance Checklist

CURRENT_LABB: labb1

## Instruction files found

- `labbs/labb1/labb1_instructions/Komplexitet_ VT2026, Datastrukturer och algoritmer DT046G, DT064G.pdf`
  - Complexity introduction/resource. It says there is no labb to submit for that section.
- `labbs/labb1/labb1_instructions/labb1/Skarmbild 2026-04-14 191925.png`
  - Graph topic page. Main goals: terminology, creating a tree from a graph, searching in a graph, DFS, BFS, and Dijkstra.
- `labbs/labb1/labb1_instructions/labb1/Skarmbild 2026-04-14 192008.png`
  - Main labb assignment screenshot.
- `labbs/labb1/labb1_instructions/labb1/Tips grafer_ VT2026, Datastrukturer och algoritmer DT046G, DT064G.pdf`
  - Practical implementation tips for parsing, graph representation, DFS, and Dijkstra.
- `labbs/labb1/labb1_instructions/labb1/ver.miun.se_courses_dt046g_edges.txt.pdf`
  - The graph input data: 48 vertices and 115 directed edges.
- `labbs/labb1/labb1_instructions/labb1/LabAdjacencylistCreator_.../GFGM_manual.md`
  - Manual for the graph creator tool used to create/export graph data.
- `labbs/labb1/labb1_instructions/The first 300 Fibonacci numbers, factored.pdf`
  - Extra complexity/Fibonacci resource, not directly part of the graph labb requirements.

## What labb1 requires

- Read the provided graph input data.
- Represent the graph. The main screenshot says adjacency matrix. The graph tips PDF says both list and matrix are possible, while a matrix can be easier for translating algorithms directly.
- Understand the input format:
  - `#` starts comment lines.
  - `M` starts metadata lines for vertex id/name.
  - numeric lines are edges: source vertex, destination vertex, weight, description.
- Implement Depth-First Search (DFS).
- Implement Breadth-First Search (BFS).
- Use DFS and BFS to decide whether the graph is connected from a chosen start node.
- If there is a problem in the graph, explain how to correct it.
- Implement Dijkstra's algorithm.
- Answer the shortest-path questions:
  - How long is the path from Nackstavagen to Forradet? Describe the walk.
  - How long is the path between L319 and D025?
  - How long is the path from Universitetet to Bite Line Vastra?

## Compliance checklist for the selected solution

Selected solution: Amar

Folder:
`friends/amar/DT046_Labs-master (1)/DT046_Labs-master/L1`

| Requirement | Status | Evidence / notes |
|---|---|---|
| Parses provided graph input | Yes | `reader.cpp` reads comments, metadata, and edge lines from `edges.txt`. |
| Stores vertex names/metadata | Yes | `meta_t` map stores vertex id to name. |
| Stores edge data with weights | Yes | `edge` has `n1`, `n2`, `weight`, and `description`. |
| Uses an adjacency matrix | Partial / uncertain | Amar uses an edge-list style adjacency list, not a 2D matrix. The tips PDF says list or matrix can be used, but the main screenshot says adjacency matrix. This is the main compliance caveat. |
| Implements DFS | Yes | `dfs.cpp` uses a stack and returns a visited vector. |
| Implements BFS | Yes | `bfs.cpp` uses a queue and returns a visited vector. |
| Checks connectedness | Yes | `main.cpp` calls DFS/BFS and checks if all nodes were visited. |
| Reports graph problem | Yes | Running the code reports node `19` as not visited from node `0`. This happens because the graph has `19 -> 3` but no reverse `3 -> 19`. |
| Explains correction for graph problem | Needs oral explanation | The likely correction is to add the reverse edge `3 19 92.03 [Stangd pizzeria]` if the route should be two-way. |
| Implements Dijkstra | Yes | `dijsktras.cpp` has `dijkstras` for distance and `dijkstras_path` for path reconstruction. |
| Uses a priority queue for Dijkstra | Yes | `std::priority_queue` with `std::greater<>`. |
| Answers Nackstavagen to Forradet | Mostly | Code uses node `24 -> 37` and prints `1726.18`. If the intended Nackstavagen node is `23`, the distance is `1620.21`. Be ready to explain node choice. |
| Answers L319 to D025 | Yes | Code uses `46 -> 47` and prints `479.65`. |
| Answers Universitetet to Bite Line Vastra | Caveat | Code calls `19 -> 20` but prints it as `20 -> 19`. In the original directed graph, `20 -> 19` has no path. After adding reverse edge `3 -> 19`, the distance is `1207.50`. |
| Easy to build and run | Yes | It compiled with `g++ -std=c++17 main.cpp reader.cpp dfs.cpp bfs.cpp dijsktras.cpp`. Run from `build_test` because `main.cpp` reads `../edges.txt`. |

## Biggest redovisning risks

1. The code uses an edge list, not an explicit adjacency matrix.
2. The graph is directed and node `19` is not reachable from the rest of the graph.
3. The third Dijkstra question is reversed in `main.cpp`: it computes Bite Line to Universitetet, not Universitetet to Bite Line.
4. The first question depends on which "Nackstavagen" vertex the teacher expects: node `23` or node `24`.

## What to say if asked about the graph problem

The input is directed. Most road edges appear twice, one in each direction. Node `19` (Bite Line West) only has the edge `19 -> 3`, not `3 -> 19`. Therefore, if we start at node `0`, DFS and BFS never reach node `19`, so the graph is not connected as a directed graph. If that was a mistake in the input, I would add the reverse edge with the same weight: `3 -> 19`, weight `92.03`.

