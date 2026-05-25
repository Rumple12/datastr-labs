# Selected Friend Code Guide - labb1

## 1. Selected Solution

Selected friend: Amar

Folder path:
`friends/amar/DT046_Labs-master (1)/DT046_Labs-master/L1`

Important files:

- `main.cpp` - starts the program and calls the labb algorithms.
- `reader.h` / `reader.cpp` - reads the graph file.
- `dfs.h` / `dfs.cpp` - depth-first search.
- `bfs.h` / `bfs.cpp` - breadth-first search.
- `dijkstras.h` / `dijsktras.cpp` - Dijkstra distance and path functions.
- `edges.txt` - the graph data.
- `CMakeLists.txt` - project build file.

Why this solution was selected:

- It is the easiest complete solution to understand in one day.
- It has separate functions for parsing, DFS, BFS, and Dijkstra.
- It compiles and runs.
- It answers the labb's graph questions, although two details need to be explained carefully.
- It avoids class inheritance, dynamic memory, and complicated helper systems.

The main caveats:

- It uses an edge list, not a true adjacency matrix.
- It detects the graph as not connected because node `19` is one-way in the input.
- The last shortest-path question is reversed in `main.cpp`.

## 2. Labb Instruction Match

The labb asks for:

1. Read the graph input.
2. Represent the graph, preferably/as stated as an adjacency matrix.
3. Implement DFS.
4. Implement BFS.
5. Use DFS/BFS to decide if the graph is connected.
6. Explain how to correct graph problems.
7. Implement Dijkstra.
8. Answer three shortest-path questions.

Where Amar handles each requirement:

| Requirement | Where in code | Notes |
|---|---|---|
| Read graph input | `parse_file` in `reader.cpp` | Reads `edges.txt`. |
| Read metadata | `read_meta` in `reader.cpp` | Stores vertex id -> name. |
| Read edges | `read_edge` in `reader.cpp` | Stores source, destination, weight, description. |
| Graph representation | `adjacency_list_t` in `reader.h` | This is an edge-list representation, not a matrix. |
| DFS | `dfs` in `dfs.cpp` | Uses a stack. |
| BFS | `bfs` in `bfs.cpp` | Uses a queue. |
| Connectedness | `is_graph_connected` in `main.cpp` | Checks if every vertex became visited. |
| Report disconnected nodes | `print_disconnected_nodes` in `main.cpp` | Prints node `19` for original input. |
| Dijkstra distance | `dijkstras` in `dijsktras.cpp` | Returns shortest distance. |
| Dijkstra path | `dijkstras_path` in `dijsktras.cpp` | Returns route as vertex ids. |
| Print labb answers | `main.cpp` | Prints distances and one path. |

Uncertain requirements:

- The main screenshot says adjacency matrix. Amar uses an edge list. The tips PDF says both list and matrix are possible. If the teacher strictly demands a matrix, Adam's solution is a better matrix reference, but Amar remains the best learning reference.
- The code computes Bite Line to Universitetet, but the question asks Universitetet to Bite Line.

## 3. Data Flow

Step by step:

1. The program starts in `main.cpp`.
2. `main` calls `parse_file("../edges.txt")`.
3. `parse_file` opens the graph file and reads it line by line.
4. For comment lines starting with `#`, it ignores the line.
5. For metadata lines starting with `M`, it stores the vertex id and place name.
6. For edge lines, it stores a directed edge: from node, to node, weight, and description.
7. `parse_file` returns `file_data`, which contains:
   - `file_data.first`: map of node ids to names.
   - `file_data.second`: vector of all edges.
8. `main` calls `dfs(0, file_data)`.
9. DFS starts at node `0`, uses a stack, follows outgoing edges, and marks visited nodes.
10. `main` checks whether all nodes were visited.
11. `main` repeats the same idea with `bfs(0, file_data)`, but BFS uses a queue.
12. Both DFS and BFS report that node `19` is not reached.
13. `main` calls Dijkstra for selected start/end nodes.
14. `dijkstras` creates a distance vector where all distances begin as infinity.
15. The start node gets distance `0`.
16. A priority queue always picks the currently closest known node.
17. The algorithm relaxes outgoing edges: if a shorter route to a neighbor is found, update that neighbor's distance.
18. When the end node is reached, the function returns the shortest distance.
19. `dijkstras_path` repeats the same search but also stores `prev`, meaning "which node did we come from?"
20. The path is rebuilt backwards from the end node to the start node, then reversed before printing.

Main data structure:

- The graph is stored as a list of edges.
- Each edge means: "from node `n1`, you can go to node `n2`, and the cost is `weight`."
- DFS, BFS, and Dijkstra all use that same edge list.

## 4. Function-By-Function Explanation

### `get_line_type(std::istream& is)`

What it does:

- Looks at the first character of the next line in the file.

Input:

- An input stream, usually the opened `edges.txt` file.

Return value:

- `COMMENT`, `META`, `EDGE`, or `END_OF_FILE`.

Why it exists:

- It helps the parser decide how to handle each line.

How it connects:

- `parse_file` calls it before reading each line.

### `read_edge(std::istream& is)`

What it does:

- Reads one edge line.

Input:

- A line like `23 1 44.62 [Nackstavagen]`.

Return value:

- An `edge` struct with source, destination, weight, and description.

Why it exists:

- It turns raw text into structured graph data.

How it connects:

- `parse_file` pushes the returned edge into `edge_list`.

### `read_meta(std::istream& is)`

What it does:

- Reads a metadata line for a node name.

Input:

- A line like `M 37 Forradet`.

Return value:

- Nothing directly; it updates the global `meta` map.

Why it exists:

- It remembers what each node id means.

How it connects:

- Later, the program can know that `37` means Forradet.

### `parse_file(std::string filename)`

What it does:

- Reads the whole graph file.

Input:

- File path, in this solution `../edges.txt`.

Return value:

- `adjacency_list_t`, a pair containing metadata and edges.

Why it exists:

- Every algorithm needs the graph before it can search it.

How it connects:

- `main` calls it first and passes the result to DFS, BFS, and Dijkstra.

### `dfs(int node, adjacency_list_t& adj_list)`

What it does:

- Searches the graph depth-first from the start node.

Input:

- `node`: start node id.
- `adj_list`: graph data.

Return value:

- A vector where each position says whether that node was visited.

Why it exists:

- The labb asks for DFS and for checking if the graph is connected.

How it connects:

- `main` calls `dfs(0, file_data)`, then checks if all nodes were visited.

Beginner explanation:

- DFS uses a stack. A stack is last-in, first-out. It goes as far as possible along one route before backing up.

### `bfs(int node, const adjacency_list_t& adj_list)`

What it does:

- Searches the graph breadth-first from the start node.

Input:

- `node`: start node id.
- `adj_list`: graph data.

Return value:

- A vector where each position says whether that node was visited.

Why it exists:

- The labb asks for BFS and for checking if the graph is connected.

How it connects:

- `main` calls `bfs(0, file_data)`, then checks if all nodes were visited.

Beginner explanation:

- BFS uses a queue. A queue is first-in, first-out. It checks all close neighbors before going farther away.

### `is_graph_connected(const std::vector<int>& visited)`

What it does:

- Checks if every node was visited.

Input:

- A visited vector from DFS or BFS.

Return value:

- `true` if all nodes were visited, otherwise `false`.

Why it exists:

- It turns the visited result into a simple "connected/not connected" answer.

How it connects:

- `main` uses it after DFS and BFS.

### `print_disconnected_nodes(const std::vector<int>& visited)`

What it does:

- Prints nodes that were not visited.

Input:

- A visited vector.

Return value:

- Nothing; it prints to the console.

Why it exists:

- The labb says that if there is a graph problem, you should say how to correct it.

How it connects:

- `main` uses it when the graph is not connected.

### `dijkstras(int start, int end, const adjacency_list_t& adj_list)`

What it does:

- Finds the shortest distance from one node to another.

Input:

- `start`: start node id.
- `end`: destination node id.
- `adj_list`: graph data.

Return value:

- The shortest distance as a `double`, or `-1` if no path is found.

Why it exists:

- The labb asks for Dijkstra's algorithm.

How it connects:

- `main` calls it to answer the labb's distance questions.

Beginner explanation:

- Dijkstra keeps the best known distance to each node.
- It always chooses the unhandled node with the smallest current distance.
- When it finds a better route to a neighbor, it updates that neighbor.

### `dijkstras_path(int start, int end, const adjacency_list_t& adj_list)`

What it does:

- Finds the actual route, not just the distance.

Input:

- `start`, `end`, and graph data.

Return value:

- A vector of node ids in walking order.

Why it exists:

- The labb asks to describe the walk for at least the Nackstavagen to Forradet question.

How it connects:

- `main` prints the path returned by this function.

### `main()`

What it does:

- Runs the whole labb program.

Input:

- It reads `../edges.txt`.

Return value:

- `0` when the program finishes.

Why it exists:

- It glues all parts together.

How it connects:

- `main` is the start point for parse, DFS, BFS, Dijkstra, and output.

## 5. Testing Plan

### Build/run test

Run from Amar's `L1` folder:

```powershell
New-Item -ItemType Directory -Force build_test
g++ -std=c++17 main.cpp reader.cpp dfs.cpp bfs.cpp dijsktras.cpp -o build_test\amar_labb1.exe
cd build_test
.\amar_labb1.exe
```

Expected important output:

```text
DFS:
Graph is not connected.
Node 19 is not visited.
BFS:
Graph is not connected.
Node 19 is not visited.
Dijkstra's algorithm:
Distance from 24 to 37: 1726.18
Path: 24 23 1 2 3 4 5 6 7 8 10 28 37
Distance from 46 to 47: 479.65
Distance from 20 to 19: 1207.5
```

Remember: the final line is printed as `20 to 19`, but the code computes `19 -> 20`.

### Normal case

Use original `edges.txt`.

Expected:

- DFS and BFS say the graph is not connected.
- Node `19` is not visited from start node `0`.
- Dijkstra still works for routes that exist.

### Graph correction case

If the route between node `3` and node `19` should be two-way, add the reverse edge in the graph data:

```text
3 19 92.03 [Stangd pizzeria]
```

Expected after correction:

- DFS/BFS from node `0` should be able to reach node `19`.
- Universitetet (`20`) to Bite Line (`19`) becomes reachable.
- Distance `20 -> 19` should be `1207.50`.

### Empty/small input case

Function-level idea:

- Try a tiny graph with only two nodes and one edge: `0 -> 1`.
- DFS/BFS from `0` should visit `0` and `1`.
- Dijkstra `0 -> 1` should return the edge weight.

Important:

- The current `main.cpp` is hard-coded for node ids like `24`, `37`, `46`, and `47`, so tiny tests should call functions directly or use a separate small test main.

### Edge case

Use a graph where one node has no incoming edge.

Expected:

- DFS/BFS from another node should report that isolated/unreachable node as not visited.
- This is exactly what happens with node `19` in the original graph.

### Larger input case

Use the original 48-node graph.

Expected:

- Metadata count should be 48 nodes.
- Edge count should be 115 directed edges.
- Dijkstra should return finite distances for reachable paths.

### Main data structure check

Add temporary print checks while studying:

- Print `file_data.first.size()` and expect `48`.
- Print `file_data.second.size()` and expect `115`.
- Print a few edges to confirm they were parsed correctly.

## 6. Redovisning Explanation Script

Here is a script you can say in simple words:

> This labb is about basic graph algorithms. The input describes places as nodes and roads as weighted directed edges. First the program reads the file and stores all node names and edges. Then I use DFS and BFS to check if all nodes can be reached from a start node. DFS uses a stack and goes deep along one path before backing up. BFS uses a queue and checks nearby nodes first.
>
> In the original graph, both DFS and BFS say the graph is not connected from node 0. The node that is not reached is node 19, Bite Line West. The reason is that the input has an edge from 19 to 3, but not from 3 to 19. If that road should be possible in both directions, I would add the reverse edge with the same weight.
>
> After that, the program uses Dijkstra's algorithm to find shortest paths. Dijkstra stores the best known distance to every node. At the start, all distances are infinity except the start node, which is 0. A priority queue chooses the node with the smallest current distance. For each outgoing edge, the algorithm checks if going through the current node gives a shorter distance. If it does, the distance is updated.
>
> The most important functions are `parse_file`, `dfs`, `bfs`, `dijkstras`, and `dijkstras_path`. The parser creates the graph data. DFS and BFS check reachability. Dijkstra calculates shortest distance. The path function also stores previous nodes so the route can be printed.
>
> The solution works for this small graph. One thing I would be careful about is that this implementation stores edges in a list and scans the edge list repeatedly. That is easy to understand, but not the fastest possible representation. With a true adjacency list or matrix, the algorithms can be more efficient.

## 7. Likely Teacher Questions

1. What is a graph?

Answer: A graph is nodes plus edges. In this labb, nodes are places and edges are roads with distances.

2. What does a directed edge mean?

Answer: It means you can travel from node A to node B, but not automatically from B to A unless the reverse edge also exists.

3. Why is node `19` not reached?

Answer: The graph has `19 -> 3`, but not `3 -> 19`, so from node `0` there is no way into node `19`.

4. How would you fix the graph if Bite Line should be reachable?

Answer: Add the reverse edge `3 -> 19` with weight `92.03`.

5. What is the difference between DFS and BFS?

Answer: DFS uses a stack and goes deep first. BFS uses a queue and explores closer nodes first.

6. What does the visited vector mean?

Answer: Each position represents a node. It tells us whether the algorithm has reached that node.

7. How do you decide if the graph is connected?

Answer: Run DFS or BFS from a start node and check if every node became visited.

8. What does Dijkstra calculate?

Answer: It calculates the shortest weighted path from a start node to another node.

9. Why does Dijkstra use a priority queue?

Answer: So it can always handle the node with the smallest known distance next.

10. What is the biggest weakness in this implementation?

Answer: It scans the whole edge list when looking for outgoing edges. That is simple, but less efficient than storing neighbors directly in an adjacency list or matrix.

## 8. One-Day Study Order

1. Read `main.cpp` first. Understand the whole program order: parse, DFS, BFS, Dijkstra.
2. Read `edges.txt` enough to understand `M` lines and edge lines.
3. Read `reader.h` and `reader.cpp`. Make sure you understand `edge`, `meta_t`, and `parse_file`.
4. Read `dfs.cpp`. Draw a tiny stack example on paper.
5. Read `bfs.cpp`. Draw a tiny queue example on paper.
6. Run the program and understand why node `19` is not visited.
7. Read `dijkstras` in `dijsktras.cpp`. Focus on `dist`, `paths_pq`, and the update step.
8. Read `dijkstras_path`. Understand the `prev` vector.
9. Memorize the three labb question node pairs:
   - `24 -> 37` in Amar's code for Nackstavagen to Forradet.
   - `46 -> 47` for L319 to D025.
   - Code computes `19 -> 20`, but the question asks `20 -> 19`.
10. Practice the oral script twice without looking at the code.

## What You Must Understand Deeply

- The input is directed.
- DFS and BFS are for reachability, not shortest weighted distance.
- Dijkstra is for shortest weighted distance.
- `dist[x]` means "best distance found so far from start to x."
- `prev[x]` means "the previous node on the best known path to x."
- Node `19` is the reason the graph is reported as not connected.
- The selected code is best for learning, but you must be honest about the edge-list vs matrix caveat.

