# Selected Friend Code Guide: Labb3

## 1. Selected Solution

Selected friend:

- `fillesten`

Folder path:

- `friends/fillesten/DOA-main (1)/DOA-main/Lab3`

Important files:

- `main.cpp`
- `Generation.cpp` / `Generation.h`
- `LinearSearch.cpp` / `LinearSearch.h`
- `BinarySearch.cpp` / `BinarySearch.h`
- `BinarySearchTree.cpp` / `BinarySearchTree.h`
- `HashTable.cpp` / `HashTable.h`
- `TimeMeasure.cpp` / `TimeMeasure.h`
- `FileManager.cpp` / `FileManager.h`

Why this solution was selected:

- It is the easiest complete solution to understand in one day.
- The file names match the labb requirements very clearly.
- The four required search methods are separated into their own files.
- The BST is built in the labb's recommended way: choose the middle element as root, then recursively build left and right subtrees.
- The timing code writes mean time, standard deviation, and sample count.
- It compiled successfully with `g++`.

Main caveat:

- The hash table works with separate chaining, but it is built with table size equal to the number of primes. The labb asks for load below 50 percent, so the table should ideally be twice as large. If the teacher asks, say: "The chaining works, but to fully satisfy the load-factor requirement I would construct it with `primeVec.size() * 2`."

## 2. Labb Instruction Match

What the labb asks for:

- Compare four own search algorithms.
- Use integer data, preferably prime numbers.
- Use the same data basis for the methods.
- Measure times for different input sizes.
- Report mean and standard deviation.
- Make graph-friendly output.
- Explain the theoretical complexity.

Where the code handles each requirement:

| Requirement | Where it is handled |
|---|---|
| Prime data | `Generation.cpp`, `GeneratePrimes` |
| Linear search | `LinearSearch.cpp`, `LinearSearch` |
| Binary search | `BinarySearch.cpp`, `BinarySearch` |
| Balanced BST | `BinarySearchTree.cpp`, `BuildBalancedBST` |
| BST lookup | `BinarySearchTree.cpp`, `BSTSearch` |
| Hash table | `HashTable.cpp`, `HashTable`, `Insert`, `Search` |
| Modulus hash | `HashTable.cpp`, `Hash` |
| Collision handling | `HashTable.cpp`, linked `HashNode` chain |
| Timing | `TimeMeasure.cpp`, `TimeCalculation`, `SearchingTime` |
| Mean/stddev | `TimeMeasure.cpp`, `TimeCalculation` |
| Output files | `FileManager.cpp`, `ClearFiles`, `WriteFile` |
| Whole program flow | `main.cpp` |

Uncertain or weak requirements:

- `GeneratePrimes` uses trial division, while the labb recommends Sieve of Eratosthenes. A `SieveOfEratosthenes` function exists in `Generation.cpp`, but `main.cpp` uses `GeneratePrimes`.
- Hash table load is not below 50 percent in the original code because `HashTable(primeVec, primeVec.size())` makes one bucket per value.
- The program creates large prime vectors, so a full run can take time.

## 3. Data Flow

Step by step:

1. Program starts in `main.cpp`.
2. `main.cpp` sets:
   - `start = 10000`
   - `increment = 10000`
   - `end = 100000`
3. For each size, `main.cpp` calls `GeneratePrimes(vectorSize)`.
4. `GeneratePrimes` creates a sorted vector of prime numbers.
5. All prime vectors are stored in `primeVectors`.
6. `ClearFiles` creates/clears the output files:
   - `BinarySearch.txt`
   - `BinarySearchTree.txt`
   - `HashTable.txt`
   - `LinearSearch.txt`
7. `main.cpp` creates small wrapper functions/lambdas for each algorithm.
8. For each prime vector, `main.cpp` calls `TimeCalculation` once per method.
9. `TimeCalculation` runs 50 samples.
10. Each sample calls `SearchingTime`.
11. `SearchingTime` chooses one existing prime from the vector by using a random index.
12. The selected algorithm searches for that prime.
13. The measured search time is returned.
14. `TimeCalculation` calculates average time and standard deviation.
15. `WriteFile` appends one result row to the correct text file.

The final result is a set of text files with rows like:

```text
N    average_time    standard_deviation    samples
```

## 4. Function-By-Function Explanation

### `main`

What it does:

- Controls the whole labb program.

Input parameters:

- None.

Return value:

- `0` when the program is done.

Why it exists:

- It creates prime data, clears output files, and starts all measurements.

How it connects:

- Calls `GeneratePrimes`, `ClearFiles`, and `TimeCalculation`.

### `GeneratePrimes(int N)`

What it does:

- Builds a vector containing the first `N` prime numbers.

Input parameters:

- `N`: how many prime numbers to generate.

Return value:

- `std::vector<int>` containing prime numbers.

Why it exists:

- All search algorithms need the same base data.

How it connects:

- `main.cpp` calls it for each data size.

### `SieveOfEratosthenes(int N)`

What it does:

- Finds prime numbers up to a maximum value `N` using the sieve method.

Input parameters:

- `N`: upper limit.

Return value:

- A vector of primes up to `N`.

Why it exists:

- It matches the method recommended in the labb instructions.

How it connects:

- It exists in the code, but `main.cpp` does not use it.

### `LinearSearch(std::vector<int>& vec, int targetInt)`

What it does:

- Checks each element from left to right until it finds `targetInt`.

Input parameters:

- `vec`: the vector to search in.
- `targetInt`: the value to find.

Return value:

- The index if found, otherwise `-1`.

Why it exists:

- It is the baseline search method.

How it connects:

- Called through `TimeCalculation`.

Complexity:

- `O(n)` because it may need to check every element.

### `BinarySearch(std::vector<int>& primeVec, int targetInt)`

What it does:

- Searches a sorted vector by repeatedly checking the middle.

Input parameters:

- `primeVec`: sorted vector of primes.
- `targetInt`: value to find.

Return value:

- The index if found, otherwise `-1`.

Why it exists:

- It shows how sorted data makes search much faster.

How it connects:

- Called through `TimeCalculation`.

Complexity:

- `O(log n)` because each comparison halves the remaining search area.

### `Node::Node(int value)`

What it does:

- Creates one BST node.

Input parameters:

- `value`: the number stored in the node.

Return value:

- Constructor, so no normal return value.

Why it exists:

- A BST is made of nodes.

How it connects:

- Used by `BuildBalancedBST`.

### `BuildBalancedBST(std::vector<int>& primeVec, int start, int end)`

What it does:

- Builds a balanced binary search tree from a sorted vector.

Input parameters:

- `primeVec`: sorted prime numbers.
- `start`: first index in the current range.
- `end`: last index in the current range.

Return value:

- Pointer to the root node of the tree/subtree.

Why it exists:

- The labb says a balanced tree can be made by choosing the middle element.

How it connects:

- `SearchingTime` uses it before timing BST search.

Complexity:

- Building the whole tree is `O(n)`.
- Searching the balanced tree is `O(log n)`.

### `BSTSearch(Node* nodePtr, int targetInt)`

What it does:

- Starts at the root and walks left or right until it finds the target or reaches `nullptr`.

Input parameters:

- `nodePtr`: current/root node.
- `targetInt`: value to find.

Return value:

- Pointer to the node if found, otherwise `nullptr`.

Why it exists:

- This is the actual BST lookup.

How it connects:

- Called by `SearchingTime`.

### `Inorder(Node* root)`

What it does:

- Prints the tree in sorted order.

Input parameters:

- `root`: tree root.

Return value:

- None.

Why it exists:

- Useful for checking that the BST is ordered.

How it connects:

- Debug/helper function, not part of the main timing flow.

### `HashNode::HashNode(int value)`

What it does:

- Creates one node in a hash bucket chain.

Input parameters:

- `value`: number stored in the node.

Return value:

- Constructor, so no normal return value.

Why it exists:

- Collisions are handled by linked nodes.

### `HashTable::Hash(int key) const`

What it does:

- Converts a key into a bucket index using modulus.

Input parameters:

- `key`: number to hash.

Return value:

- `key % size`.

Why it exists:

- The labb explicitly asks for a simple modulus hash function.

### `HashTable::HashTable(std::vector<int> primeVec, int reservedSize)`

What it does:

- Creates a hash table and inserts all primes.

Input parameters:

- `primeVec`: values to store.
- `reservedSize`: number of buckets.

Return value:

- Constructor, so no normal return value.

Why it exists:

- The hash table must be built before it can be searched.

How it connects:

- `SearchingTime` constructs it before timing hash search.

### `HashTable::Insert(int data)`

What it does:

- Calculates a bucket and inserts a new node at the front of that bucket's linked list.

Input parameters:

- `data`: number to insert.

Return value:

- None.

Why it exists:

- Used to fill the hash table.

### `HashTable::Search(int targetData)`

What it does:

- Goes to the bucket where the value should be, then walks through that linked list.

Input parameters:

- `targetData`: value to find.

Return value:

- The found value, or `0` when not found.

Why it exists:

- This is the hash table lookup method.

Complexity:

- Average `O(1)` if the table is well-sized and collisions are few.
- Worst case `O(n)` if many values land in the same bucket.

### `ClearFiles(const std::vector<std::string>& fileNames)`

What it does:

- Opens each output file and writes a header.

Input parameters:

- `fileNames`: list of files to clear/create.

Return value:

- None.

Why it exists:

- Makes output files clean before new measurements.

### `WriteFile(const std::string& fileName, const std::string& output)`

What it does:

- Appends one output row to a file.

Input parameters:

- `fileName`: where to write.
- `output`: text row to append.

Return value:

- None.

Why it exists:

- Saves data for graphs and report/redovisning.

### `TimeCalculation(...)`

What it does:

- Runs one search method 50 times for one input size.
- Calculates average time and standard deviation.
- Writes one row to the output file.

Input parameters:

- Function pointer to the search function.
- Vector to search in.
- Output filename.

Return value:

- None.

Why it exists:

- The labb requires repeated timing measurements.

### `SearchingTime(...)`

What it does:

- Picks a random existing prime from the vector.
- Runs the chosen method once.
- Measures only the search part.

Input parameters:

- Search function pointer.
- Vector to search in.
- Search method name.

Return value:

- Time in milliseconds.

Why it exists:

- Keeps timing logic separate from average/stddev logic.

## 5. Testing Plan

Compile test:

```powershell
cd "C:\Users\Jake_\OneDrive - Mittuniversitetet\EDU\1.1 GREEN\9 DT046G datast\friends\fillesten\DOA-main (1)\DOA-main\Lab3"
g++ -std=c++14 BinarySearch.cpp BinarySearchTree.cpp FileManager.cpp Generation.cpp HashTable.cpp LinearSearch.cpp TimeMeasure.cpp main.cpp -o lab3_check.exe
```

This compile test passed.

Normal case:

- Data: first 10 or 100 primes.
- Search for a known prime, for example `13`.
- Expected: linear and binary return a valid index, BST returns a node pointer, hash search returns `13`.

Edge case:

- Search for a number that is not prime, for example `12`.
- Expected: linear and binary return `-1`, BST returns `nullptr`, hash search returns `0`.

Small input case:

- Data: `[2, 3, 5]`.
- Search for `2`, `3`, and `5`.
- Expected: all methods find them.

Larger input case:

- Generate `10000` primes.
- Search for a random existing prime from the vector.
- Expected: all methods find it.

Main data-structure check:

- For BST, call `Inorder(root)`.
- Expected: output is sorted ascending, proving the BST ordering is correct.

Hash collision check:

- Use a small table size and insert values that collide, for example values where `value % size` is the same.
- Expected: `Search` can still find each value by walking the linked list.

Output check:

- Run the full program or a smaller version.
- Expected files:
  - `BinarySearch.txt`
  - `BinarySearchTree.txt`
  - `HashTable.txt`
  - `LinearSearch.txt`
- Each file should contain rows with `N`, average time, standard deviation, and sample count.

## 6. Redovisning Explanation Script

Here is a script you can say orally:

"This labb compares four ways to search for integer values. I use prime numbers as the common data set, because the labb asks for predictable integer data and primes are sorted, which is useful for binary search and for building a balanced BST.

The program starts in `main.cpp`. It creates prime vectors of different sizes, clears the output files, and then measures four search methods: linear search, binary search, binary search tree search, and hash table search.

Linear search is the simplest method. It checks values one by one from the beginning of the vector. That means its time complexity is `O(n)`, because in the worst case it may check every element.

Binary search works because the prime vector is sorted. It checks the middle value. If the target is smaller, it continues in the left half. If the target is larger, it continues in the right half. Each step removes half the remaining values, so the complexity is `O(log n)`.

The binary search tree is built from the sorted prime vector by choosing the middle element as the root. Then the left half becomes the left subtree and the right half becomes the right subtree. This creates a balanced tree. Searching the tree is similar to binary search: go left if the target is smaller, go right if it is larger. A balanced tree gives `O(log n)` search.

The hash table uses `key % size` to decide which bucket a value belongs in. If several values land in the same bucket, the code stores them in a linked list. Searching first jumps to the bucket, then checks the linked list. On average this is close to `O(1)`, but if many collisions happen the worst case can become `O(n)`.

The timing code runs each method multiple times. It chooses a random existing prime value, measures the search time, repeats this 50 times, then writes the average time and standard deviation to a text file. Those files can be used to make graphs.

One thing I noticed is that the hash table in this code is created with the same size as the number of values. The labb says the load should be below 50 percent, so a safer version would create the table with about twice as many buckets. The collision handling still works, but the load-factor requirement is the main thing I would improve."

## 7. Teacher Questions

1. What is this labb about?
   - It is about comparing search algorithms and seeing how data structures affect search time.

2. Why use prime numbers?
   - They give predictable integer data, are naturally sorted, and can be used by all four methods.

3. What is linear search?
   - It checks one value at a time until it finds the target or reaches the end.

4. Why is linear search `O(n)`?
   - Because if there are `n` values, it may need to check all `n`.

5. Why does binary search need sorted data?
   - Because it decides whether to continue left or right by comparing the target with the middle value.

6. Why is binary search `O(log n)`?
   - Because each step halves the remaining search area.

7. How is the BST built?
   - It chooses the middle element as root, then recursively builds the left and right subtrees from the two halves.

8. Why does a balanced BST matter?
   - If the tree is balanced, search height is about `log n`. If it is unbalanced, it can become like a linked list and search can be `O(n)`.

9. How does the hash table handle collisions?
   - Each bucket is a linked list. If two values get the same hash index, both are stored in that bucket chain.

10. What is the weakness in this selected hash table?
   - The table size should ideally be twice the number of values to keep load below 50 percent. The original uses equal size, so the load is higher than the instruction recommends.

## 8. One-Day Study Order

1. Study the instruction checklist first.
2. Open `main.cpp` and understand the full program flow.
3. Study `Generation.cpp` so you know where the prime numbers come from.
4. Study `LinearSearch.cpp`; it is the easiest algorithm.
5. Study `BinarySearch.cpp`; focus on `low`, `high`, and `mid`.
6. Study `BinarySearchTree.cpp`; draw a small tree from `[2, 3, 5, 7, 11, 13, 17]`.
7. Study `HashTable.cpp`; understand buckets, modulus, and linked-list collisions.
8. Study `TimeMeasure.cpp`; understand samples, average, and standard deviation.
9. Practice the oral script out loud.
10. Memorize the hash-table caveat so you can answer honestly if asked.
