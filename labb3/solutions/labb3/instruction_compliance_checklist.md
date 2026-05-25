# Labb3 Instruction Compliance Checklist

Current labb: `labb3`

Main instruction file found:

- `labbs/labb3/labb3-instruction/search labb3 instrucitons.pdf`

Supporting instruction/tip files found:

- `labbs/labb3/labb3-instruction/(tips) Godis_ VT2026, Datastrukturer och algoritmer DT046G, DT064G.pdf`
- `labbs/labb3/labb3-instruction/Sokning_ VT2026, Datastrukturer och algoritmer DT046G, DT064G.pdf`
- `labbs/labb3/labb3-instruction/Self-balancing binary search tree - Wikipedia.pdf`
- `labbs/labb3/labb3-instruction/till heltalsform ... Hashfunktionen ... .pdf`
- PNG screenshots about hash functions and separate chaining.

The `lab3_zip` folder contains duplicates of the same instruction/support material.

## What The Labb Requires

The labb is about comparing search algorithms and the data structures that make searching faster.

You must compare four self-implemented search methods:

- Sequential search / linear search.
- Binary search.
- Lookup in a binary search tree.
- Lookup in a hash table.

The labb uses integer values. The search data should be based on a prime-number series.

The program should collect timing data for different input sizes so that the results can be graphed and compared with theoretical complexity.

## Required Program Structure

The instruction says the code should be structured with related functions grouped in header files and separate cpp files. It also asks for readable names and helpful comments.

Suggested areas:

- Data generation.
- Search algorithms.
- Time measurement.
- Data reporting / graph data output.

## Data Requirements

- Use the same original data for all search methods.
- The labb recommends prime numbers as data.
- The recommended prime-generation method is the Sieve of Eratosthenes.
- Search values should relate to the search data. Searching completely unrelated values gives misleading measurements.

## Search Algorithm Requirements

- Linear search should scan values one by one.
- Binary search should work on sorted input.
- The binary search tree should be built from the prime-number list.
- The labb does not require a self-balancing tree implementation like AVL or red-black trees.
- A balanced BST can be created by choosing the middle element as root, then recursively doing the same for left and right halves.
- The BST representation can be pointer-based nodes or a continuous vector representation, but the choice should be explainable.
- The hash table should use a simple modulus operation.
- The hash table should have load below 50 percent.
- Hash collisions should be handled, preferably with linked lists / separate chaining.
- It is useful to know the deepest collision chain.

## Timing Requirements

- Measure search time for suitably large data series.
- A single search is too short to measure reliably.
- Either perform many searches and divide by the number of searches, or search for a fixed time and calculate time per search.
- Each measurement series for an input size should contain at least 10 measurements.
- More measurements are better.
- Calculate or discuss standard deviation.

## Output / Reporting Requirements

The program should save results in a simple text format that can be used for graphs.

Accepted output style:

- Store all raw data points: method, input size, time, series.
- Or store mean, standard deviation, sample count, and relevant metadata.

For redovisning, you need:

- Explained and well-structured program code.
- Graphs with measured series and error margins.
- A theoretical complexity fit or explanation.
- Explanation of why graph and theory match or differ.

## Compliance Checklist

- [ ] Implements linear search manually.
- [ ] Implements binary search manually.
- [ ] Implements binary search tree lookup manually.
- [ ] Implements hash table lookup manually.
- [ ] Uses integer search data.
- [ ] Uses prime-number data.
- [ ] Uses same base data for all four methods.
- [ ] Binary search receives sorted data.
- [ ] BST is built from the prime list.
- [ ] BST is balanced or the tree-shape choice is clearly motivated.
- [ ] Hash table uses modulus hashing.
- [ ] Hash table keeps load below 50 percent, or this weakness is fixed/explained.
- [ ] Hash table handles collisions with chaining or another clear method.
- [ ] Performs repeated timing measurements.
- [ ] Has at least 10 measurements per data point.
- [ ] Calculates or reports standard deviation.
- [ ] Writes graph-friendly output files.
- [ ] Code is split into understandable files.
- [ ] Function and variable names are explainable.
- [ ] You can explain complexity: linear `O(n)`, binary search `O(log n)`, balanced BST `O(log n)`, hash table average `O(1)`.

## Notes For Redovisning

The teacher is likely to care less about tiny timing differences and more about whether you understand why the algorithms behave differently.

The safest explanation is:

- Linear search is simple but grows linearly.
- Binary search is fast because sorted data lets it remove half the remaining range each step.
- A balanced BST is similar in idea to binary search, but stored as nodes.
- A hash table is fastest on average because the hash function points directly to the bucket.
- Collisions make hash tables slower, so load factor and chaining matter.
