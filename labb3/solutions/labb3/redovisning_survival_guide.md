# Labb3 Redovisning Survival Guide

## What The Labb Is About

This labb is about searching.

The main question is:

How fast can we find a value if the data is stored in different ways?

The four methods are:

- Linear search.
- Binary search.
- Binary search tree search.
- Hash table search.

## Data Structure / Algorithm Used

Linear search:

- Data structure: normal vector.
- Algorithm: check each value one by one.

Binary search:

- Data structure: sorted vector.
- Algorithm: check the middle, then continue in left or right half.

Binary search tree:

- Data structure: pointer-based tree nodes.
- Algorithm: start at root, then go left or right.

Hash table:

- Data structure: vector of bucket pointers.
- Algorithm: use `key % size` to jump to a bucket.
- Collision handling: linked list in the bucket.

## Why It Works

Linear search works because it eventually checks every value.

Binary search works because the vector is sorted. If the target is smaller than the middle, it cannot be in the right half. If it is larger, it cannot be in the left half.

The BST works because every node follows this rule:

- Smaller values are in the left subtree.
- Larger values are in the right subtree.

The hash table works because the hash function gives the expected bucket for a value. If there is a collision, the linked list stores multiple values in that bucket.

## Complexity In Beginner Language

Linear search: `O(n)`

- If the list doubles, the work can roughly double.
- It is simple but slow for large data.

Binary search: `O(log n)`

- Each step removes half the remaining values.
- Very fast for sorted data.

Balanced BST search: `O(log n)`

- Similar idea to binary search, but stored as nodes.
- This only stays true if the tree is balanced.

Hash table search: average `O(1)`, worst case `O(n)`

- Usually it jumps directly to the right bucket.
- If too many values collide in one bucket, it must search through a chain.

## Likely Teacher Questions And Short Answers

1. What are you comparing?
   - Four search methods: linear, binary, BST, and hash table.

2. What data do you search in?
   - Prime numbers stored as integers.

3. Why does binary search need sorted input?
   - Because it uses the middle value to decide which half can still contain the target.

4. How do you build the BST?
   - I take the middle value as root, then recursively build left and right subtrees.

5. Why not insert sorted primes one by one into a normal BST?
   - That would create an unbalanced tree, almost like a linked list.

6. What does the hash function do?
   - It converts the value into a bucket index using modulus.

7. What is a collision?
   - When two values get the same hash bucket.

8. How are collisions handled?
   - With a linked list in the bucket.

9. What is standard deviation?
   - It shows how spread out the timing measurements are.

10. What would you improve?
   - I would set the hash table size to about twice the number of values so the load is below 50 percent, matching the labb instruction.

## Common Mistakes To Avoid

- Do not say binary search works on unsorted data.
- Do not say a BST is always `O(log n)`. It is `O(log n)` when balanced.
- Do not ignore hash collisions.
- Do not say hash search is always `O(1)`. Say average `O(1)`.
- Do not forget that the selected code's hash table load is a caveat.
- Do not mix up generating primes with searching primes.
- Do not include tree/hash construction time when explaining search timing, unless specifically discussing setup cost.
- Do not say standard deviation is the average. It measures spread around the average.

## Parts Of The Code To Understand Deeply

Must understand:

- `main.cpp`: how the whole experiment starts.
- `GeneratePrimes`: where the data comes from.
- `LinearSearch`: simple baseline.
- `BinarySearch`: `low`, `high`, `mid`.
- `BuildBalancedBST`: why middle element creates balance.
- `BSTSearch`: left/right movement.
- `HashTable::Hash`: modulus index.
- `HashTable::Insert`: linked-list collision handling.
- `HashTable::Search`: bucket lookup then chain scan.
- `TimeCalculation`: samples, mean, standard deviation, output.

## Fast Oral Summary

"The labb compares four ways to search for prime-number data. Linear search checks everything one by one, so it is `O(n)`. Binary search uses sorted data and halves the search area each time, so it is `O(log n)`. The BST is built balanced from the sorted prime vector by choosing the middle element as the root, so searching it is also `O(log n)`. The hash table uses `key % size` to find a bucket and handles collisions with linked lists, so average search is close to `O(1)`. The program measures each method many times and writes average time, standard deviation, and sample count to text files for graphs."

## One-Day Plan

Morning:

- Read the labb checklist.
- Understand the four algorithm ideas without code.
- Draw binary search and BST examples on paper.

Midday:

- Read `main.cpp`.
- Read `Generation.cpp`.
- Read `LinearSearch.cpp` and `BinarySearch.cpp`.

Afternoon:

- Read `BinarySearchTree.cpp`.
- Draw how `BuildBalancedBST` creates a tree.
- Read `HashTable.cpp`.
- Practice explaining collisions.

Evening:

- Read `TimeMeasure.cpp`.
- Practice the oral summary.
- Drill the 10 teacher questions.
- Memorize the hash-table caveat.
