# Friend Solution Evaluation - labb1

## Submission inventory

Exact `friends/*/labb1` folder found:

| Friend | Exact labb1 folder | Notes |
|---|---:|---|
| 1. adam | Yes | `friends/1. adam/labb1`, source is nested inside `datastrukturlabb1 (2)/datastrukturlabb1`. |
| amar | No | Alternate labb1-like folder found: `friends/amar/DT046_Labs-master (1)/DT046_Labs-master/L1`. |
| Andre Nordlund | No | No labb1-like source folder found in this pass. |
| atemmel | No | No labb1-like source folder found in this pass. |
| basharlevin | No | No labb1-like source folder found in this pass. |
| fillesten | No | No labb1-like source folder found in this pass. |
| isaac1209 | No | No labb1-like source folder found in this pass. |
| jonas carlsson | No | No labb1-like source folder found in this pass. |
| keppoloco | No | No labb1-like source folder found in this pass. |
| linsjb | No | Alternate labb1-like folder found: `friends/linsjb/laborationer/laboration_1`. |
| oscar fredriksson | No | No labb1-like source folder found in this pass. |
| taha | No | Alternate labb1-like folder found: `friends/taha/datastrukturer_algoritmer/labb1_c`. |
| typlias | No | No labb1-like source folder found in this pass. |

## Candidate source files

### 1. adam

Folder:
`friends/1. adam/labb1/datastrukturlabb1 (2)/datastrukturlabb1`

Important files:

- `main.cpp`
- `reader.h`
- `reader.cpp`
- `matrix.h`
- `matrix.cpp`
- `dijkstra.h`
- `dijkstra.cpp`
- `export`
- `CMakeLists.txt`

Source size: 7 C++ source/header files, about 318 source lines.

### Amar

Folder:
`friends/amar/DT046_Labs-master (1)/DT046_Labs-master/L1`

Important files:

- `main.cpp`
- `reader.h`
- `reader.cpp`
- `dfs.h`
- `dfs.cpp`
- `bfs.h`
- `bfs.cpp`
- `dijkstras.h`
- `dijsktras.cpp`
- `edges.txt`
- `CMakeLists.txt`

Source size: 9 C++ source/header files, about 336 source lines.

### linsjb

Folder:
`friends/linsjb/laborationer/laboration_1`

Important files:

- `src/main.cpp`
- `src/Makefile`
- `src/matrix1.txt`
- `src/matrix2.txt`
- `src/matrix3.txt`
- `src/matrix4.txt`
- `src/heavyMatrix.txt`
- `Laboration 1 instruktioner.md`

Source size: 1 C++ file, about 210 source lines.

### Taha

Folder:
`friends/taha/datastrukturer_algoritmer/labb1_c`

Important files:

- `main.cpp`
- `reader.h`
- `reader.cpp`
- `graph.h`
- `graph.cpp`
- `dijkstra.h`
- `dijkstra.cpp`
- `edges`
- `smalledges`
- `CMakeLists.txt`

Source size: 7 C++ source/header files, about 300 source lines.

## Reviews

### Friend: Amar

Instruction compliance:

- Clearly implements parsing, DFS, BFS, Dijkstra, connectedness check, and the three Dijkstra question calls.
- Uses `edges.txt`, which matches the Sundsvall graph data.
- Does not build an explicit adjacency matrix; it uses metadata plus an edge list. The tips PDF allows list or matrix, but the main screenshot says adjacency matrix, so this is the main uncertain requirement.
- Correctly detects that node `19` is not reachable from node `0` in the directed graph.
- Third question is reversed in `main.cpp`: it computes `19 -> 20`, while the instruction asks `20 -> 19`.

Simplicity:

- Very beginner-friendly compared with the others.
- No class hierarchy and no dynamic memory.
- Each algorithm has its own small file.
- `main.cpp` is easy to follow: parse, DFS, BFS, Dijkstra.

Redovisning risk:

- Low to medium.
- You can explain it after one day because the functions are small and direct.
- Main things to prepare: edge list vs adjacency matrix, disconnected node `19`, and reversed third question.

Code quality:

- Clear enough names: `dfs`, `bfs`, `dijkstras`, `dijkstras_path`, `parse_file`.
- Typo in filename `dijsktras.cpp`, but it still builds when named correctly in the compile command/CMake.
- Dijkstra distance and path are split into two functions, which is understandable but repeats code.

Complexity:

- DFS/BFS scan all edges for each visited node, so they are about `O(V * E)` in this implementation.
- Dijkstra also scans all edges for each processed node and uses a priority queue, so a beginner-safe explanation is: "slower than a proper adjacency-list version, but fine for this small graph."
- With a real adjacency list of neighbors, DFS/BFS would be `O(V + E)` and Dijkstra would be about `O((V + E) log V)`.

### Friend: 1. adam

Instruction compliance:

- Has a parser, a `Graph`/matrix class, BFS, DFS, and Dijkstra.
- The matrix requirement is better represented here than in Amar's solution.
- `main.cpp` only runs one Dijkstra query (`23 -> 37`) and comments out matrix printing, BFS, and DFS.
- Does not answer all three final shortest-path questions in the active program.
- Does not clearly discuss/fix the disconnected node `19`.

Simplicity:

- Moderate.
- The class is understandable, but more moving parts than Amar.
- Dijkstra prints node ids, not place names.
- Some comments are helpful, but the structure is a little harder to present cleanly.

Redovisning risk:

- Medium.
- You would need to explain why key labb pieces are commented out in `main.cpp`.
- If the teacher asks for all three questions, the active program is incomplete.

Code quality:

- Matrix structure is useful.
- `dijkstra.h` includes itself and uses uppercase/lowercase file naming inconsistently (`Matrix.h` vs `matrix.h`), which works on Windows but is not clean.
- Hard-coded `SIZE = 48`, which fits this graph but is less general.

Complexity:

- Matrix neighbor scans are `O(V)` per node.
- DFS/BFS on matrix are roughly `O(V^2)`.
- Dijkstra on matrix is roughly `O(V^2 log V)` here because it scans all possible neighbors and uses a priority queue.

### Friend: Taha

Instruction compliance:

- Has parser, graph traversal functions, and Dijkstra.
- Uses an edge-list/object structure rather than adjacency matrix.
- `main.cpp` uses an absolute path from Taha's own machine, so it does not run in this workspace as-is.
- Running the compiled program failed because parsing produced no usable graph from that hard-coded path.

Simplicity:

- Medium to low.
- Uses classes and inheritance (`Dijkstra : public Graph`), dynamic memory, and several helper methods.
- More to explain than Amar.

Redovisning risk:

- High.
- Absolute path is a major practical problem.
- There are subtle code risks: `delete visited` should be `delete[] visited`, and `visited[...] = visited` relies on pointer-to-bool conversion.

Code quality:

- Good intention with named classes.
- But the implementation has enough technical traps that it is risky for a one-day study plan.

Complexity:

- Dijkstra scans all edges while processing nodes, so about `O(V * E)` plus priority queue work.
- BFS/DFS depend on helper functions that scan edge data.

### Friend: linsjb

Instruction compliance:

- Uses adjacency matrices and has BFS, DFS, and a Dijkstra-like function.
- Appears to be from a different or older version of labb1, using small matrix files rather than the Sundsvall graph input.
- The included instruction markdown mentions minimum spanning tree and four graph runs, which does not match the current screenshot instructions.
- Running the program failed on the provided matrix sample.

Simplicity:

- Single-file layout is simple at first glance.
- But the algorithm logic is mixed together in one long file.
- It does not match the current input format.

Redovisning risk:

- Very high.
- It is not a good base for the current labb1 redovisning.

Code quality:

- Uses matrices, queues, stacks, and output tracing.
- Dijkstra implementation appears suspicious and crashed during testing.

Complexity:

- Matrix traversal is generally `O(V^2)`.
- Not worth using for this labb because the assignment data format is different.

## Ranking

| Rank | Friend | Why this rank | Simplicity | Instruction match | Redovisning risk |
|---:|---|---|---|---|---|
| 1 | Amar | Clearest complete graph-labb structure. Parses Sundsvall data, runs DFS/BFS, runs Dijkstra, and answers the main questions with explainable caveats. | High | Medium-high | Low-medium |
| 2 | 1. adam | Best match for adjacency matrix, but active `main.cpp` only answers one Dijkstra question and comments out DFS/BFS. | Medium | Medium | Medium |
| 3 | Taha | Has the right algorithm ideas, but absolute path and runtime failure make it risky. | Medium | Medium-low | High |
| 4 | linsjb | Matrix code is present, but it appears to solve a different/older labb format and crashed in testing. | Medium | Low | Very high |

## Picks

- Best overall inspiration: Amar.
- Simplest implementation: Amar.
- Most instruction-compliant implementation: Amar overall, with Adam as the best matrix-specific reference.
- Best code to study if you only have 1 day: Amar.

## Verification performed

Compiled and ran Amar with:

```powershell
g++ -std=c++17 main.cpp reader.cpp dfs.cpp bfs.cpp dijsktras.cpp -o build_test\amar_labb1.exe
cd build_test
.\amar_labb1.exe
```

Observed output:

```text
DFS:
Graph is not connected.
Node 19 is not visited.
BFS:
Graph is not connected.
Node 19 is not visited.
Dijkstra's algorithm:
Nackstavagen till Forradet
Distance from 24 to 37: 1726.18
Path: 24 23 1 2 3 4 5 6 7 8 10 28 37
Distance from 46 to 47: 479.65
Distance from 20 to 19: 1207.5
```

Important note: the final printed line says `20 to 19`, but the code actually calls `dijkstras(19, 20, file_data)`.

