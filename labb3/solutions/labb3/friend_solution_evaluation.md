# Labb3 Friend Solution Evaluation

Current labb: `labb3`

Selection goal: pick the solution that is easiest to understand, safest to redovisa after one day of study, and reasonably aligned with the labb instructions.

## Friend Submissions Found

| Friend | Folder / source state | Important files |
|---|---|---|
| 1. adam | Zip-only folder, inspected inside zip | `algoritmer.cpp`, `Data_generator.cpp`, `Timer.cpp`, `Output.cpp`, `Node.h` |
| amar | Expanded source | `data_gen.*`, `lin_n_bin_search.*`, `bin_search_tree.*`, `hash_table.*`, `data_reporting.*`, `main.cpp` |
| Andre Nordlund | Expanded Visual Studio solution | `generation.*`, `algoritms.*`, `timer.*`, `output.*`, `Source.cpp` |
| atemmel | Compact source | `main.cpp`, `bst.hpp`, `hash.hpp`, `stopwatch.hpp`, `plot.py` |
| basharlevin | Expanded CLion/CMake project | `gen_data.*`, `lin_search.*`, `bin_search.*`, `bin_tree.*`, `hash_table.*`, `main.cpp` |
| fillesten | Expanded CMake project | `Generation.*`, `LinearSearch.*`, `BinarySearch.*`, `BinarySearchTree.*`, `HashTable.*`, `TimeMeasure.*`, `FileManager.*`, `main.cpp` |
| jonas carlsson | Broad repo found, no clear labb3 search solution in inspected path | mostly graph/traversal and labb2-style files |
| linsjb | Expanded labb3 folder | `number_manager.h`, `search_algorithms.h`, `BST_node.h`, `hash_table.h`, `Alg_search.*`, `main.cpp` |
| oscar fredriksson | Expanded header-heavy project | `linear.h`, `binary.h`, `bst.h`, `hash.h`, `main.cpp`, `plot.py` |
| taha | Expanded CMake project | `searchLinear.*`, `searchBinary.*`, `BST_Search.*`, `Hash_Search.*`, `saveData.*`, `main.cpp` |
| typlias | Expanded compact project | `search.*`, `main.cpp`, result text files, `labb3.m` |

## Reviews

### Friend: 1. adam

Instruction compliance:

- Implements all four methods and generates prime data.
- Builds a balanced BST from the middle of the vector.
- Hash table uses `value % size` and table size is `2 * vector->size()`, which matches the load-factor idea.
- Outputs timing data files.

Simplicity:

- The code is fairly readable and commented in Swedish.
- It uses raw pointers and dynamically allocated nodes, which must be understood.

Redovisning risk:

- High. Recursive binary search calls do not return their recursive result.
- Hash search mutates the stored bucket pointer while searching, so repeated searches can corrupt the table.
- `main.cpp` uses very large values, so running the original program can be impractical.

Code quality:

- Clear file split, but pointer ownership and memory cleanup are incomplete.
- The timing code has filename mismatches, so special BST/hash timing branches may not run as intended.

Complexity:

- Intended: linear `O(n)`, binary `O(log n)`, balanced BST `O(log n)`, hash average `O(1)`.
- Bugs make the practical behavior risky.

### Friend: amar

Instruction compliance:

- Contains implementations for all four methods.
- Contains prime generation, random generation, BST, hash table, and reporting code.
- Has a balanced-tree helper.

Simplicity:

- Many old/commented versions remain in the files.
- Several measurement functions and inactive code paths make it harder to know what is actually used.

Redovisning risk:

- Medium to high. `main.cpp` currently only runs the hash-table measurement, while other method calls are commented out.
- Linear search starts at index `2`, so it skips the first two elements.
- Hash table is global and can accumulate state between measurements.

Code quality:

- Split into sensible files, but too much experimental/commented code.
- Harder than necessary for one-day study.

Complexity:

- Intended complexity is correct, but current execution does not clearly compare all four methods.

### Friend: Andre Nordlund

Instruction compliance:

- Implements prime generation, linear search, binary search, balanced BST lookup, hash table lookup, timing, and output files.
- Uses hash table size `2 * vector->size()`, which matches the load-below-50-percent requirement.

Simplicity:

- Good comments and clear file names.
- Pointer-based structures are understandable.

Redovisning risk:

- Medium to high. Recursive binary search does not return recursive calls.
- Hash search changes the hash table bucket pointer while searching, which damages the table.
- Timing searches random `rand()` values instead of values clearly related to the prime set, so many measurements are misses.

Code quality:

- Nice structure, but the above bugs are serious enough to avoid as the main inspiration.

Complexity:

- The intended theory is good, but implementation risk is too high.

### Friend: atemmel

Instruction compliance:

- Implements linear search, binary search, balanced BST, hash table with separate chaining, timing, and graph data.
- Hash table size is `2 * number_of_items`, so load is under 50 percent.
- BST is built recursively from the middle element.

Simplicity:

- The data structures themselves are short and elegant.
- Uses templates, `unique_ptr`, `forward_list`, a thread-based timer, and a separate prime input file named `primes`.

Redovisning risk:

- Medium. Strong implementation, but more advanced C++ than needed for a beginner.
- The included folder does not obviously contain the required `primes` input file, so running the original program is less direct.
- The output is "number of searches completed in one second", not the most straightforward mean-time table.

Code quality:

- Clean and compact.
- Best for someone comfortable explaining templates and iterators.

Complexity:

- Linear `O(n)`, binary `O(log n)`, balanced BST `O(log n)`, hash average `O(1)`.

### Friend: basharlevin

Instruction compliance:

- Contains the four algorithms and timing/reporting logic.
- Contains prime generation and hash table code.

Simplicity:

- File split is clear.
- Main logic is harder to trust because some calls are commented and data choices are mixed.

Redovisning risk:

- High. The balanced BST builder stores `mid` as the node value instead of `my_vec[mid]`.
- The measurement searches random data against prime-built structures, creating many misses.
- Binary search is commented out in `main.cpp`.

Code quality:

- Basic functions are readable, but correctness risk is high.

Complexity:

- Intended theory is normal, but the BST bug breaks the expected behavior.

### Friend: fillesten

Instruction compliance:

- Implements all four required methods in separate files.
- Uses prime-number data.
- Binary search works on sorted prime vectors.
- BST is built balanced by recursively choosing the middle element.
- Hash table uses modulus and separate chaining.
- Timing produces mean and standard deviation with 50 samples.
- Writes text files suitable for graphs.

Simplicity:

- Best one-day candidate.
- Each file has a clear job.
- The algorithms are written in direct beginner-friendly C++.
- No templates are needed for the main data structures.

Redovisning risk:

- Low to medium. You can explain most of it after one day.
- Main caveat: `HashTable` is built with `reservedSize = primeVec.size()`, so the load factor is about 100 percent, not below 50 percent as the instruction asks.
- Prime generation uses trial division in `GeneratePrimes`; a Sieve function exists but is not the one used in `main.cpp`.

Code quality:

- Clear names and file structure.
- Compiled successfully with:
  `g++ -std=c++14 BinarySearch.cpp BinarySearchTree.cpp FileManager.cpp Generation.cpp HashTable.cpp LinearSearch.cpp TimeMeasure.cpp main.cpp -o lab3_check.exe`

Complexity:

- Linear search: `O(n)`.
- Binary search: `O(log n)`.
- Balanced BST search: `O(log n)`.
- Hash table search: average near `O(1)`, worst case `O(n)` if many collisions.

### Friend: jonas carlsson

Instruction compliance:

- A broad repository exists, but I did not find a clear labb3 search implementation in the inspected path.
- Source files are mostly graph traversal, sorting, queue/stack, and labb2-style measurement files.

Simplicity:

- Not usable as labb3 inspiration without more searching or a clearer folder.

Redovisning risk:

- High, because it does not clearly match the labb3 assignment.

Code quality:

- Not evaluated as a labb3 solution.

Complexity:

- Not applicable for labb3 search comparison.

### Friend: linsjb

Instruction compliance:

- Implements the four search approaches and outputs timing data.
- Generates primes.
- Has hash table chaining via vector buckets.

Simplicity:

- Some functions are simple, but the control flow goes through a menu and an `Alg_search` wrapper.
- Search functions return `void` in places, so correctness is not checked clearly.

Redovisning risk:

- Medium to high. BST inserts sorted prime data into a normal BST, which degenerates into a linked list rather than a balanced tree.
- Binary search has unusual recursion boundaries.
- Prime generation is simple trial division, not the recommended sieve.

Code quality:

- Good attempt, but too many uncertainties for the safest choice.

Complexity:

- Linear `O(n)`.
- Binary intended `O(log n)`.
- BST likely becomes `O(n)` because sorted insertion creates an unbalanced tree.
- Hash average depends on bucket distribution.

### Friend: oscar fredriksson

Instruction compliance:

- Implements the four algorithms, prime generation, timing, output files, and plotting.
- Balanced BST is built from the middle.
- Hash table uses chaining.

Simplicity:

- Nice file split and short headers.
- Uses templates and class wrappers, but still readable.

Redovisning risk:

- Medium. `Linear_Search::find` increments before checking, so it skips the first element and can dereference `end`.
- Hash insertion also increments before inserting, so it skips the first element.
- Very large input sizes may make full runs slow.

Code quality:

- Clean-looking code, but the iterator bugs are enough to avoid as the main inspiration.

Complexity:

- Intended theory is correct.

### Friend: taha

Instruction compliance:

- Contains all four algorithms and a large benchmark framework.
- Uses a sieve to generate primes.
- Balanced BST and hash table are present.

Simplicity:

- More complex than needed.
- Uses enums, nested pair typedefs, large global settings, and many cases.

Redovisning risk:

- Medium to high. `searchBinary` starts with `right = vec.size()`, which risks one-past access.
- BST setup has a one-past call in one place.
- Hash table size is `vec.size() / 2`, which is above the requested load, not below 50 percent.
- Random search values are index-like, not clearly prime values.

Code quality:

- Ambitious, but not the easiest or safest to explain in one day.

Complexity:

- Intended theory is normal, but measurement correctness is uncertain.

### Friend: typlias

Instruction compliance:

- Implements the four methods, prime generation, timing, standard deviation, and output files.
- Hash table uses chaining and resizes.

Simplicity:

- Compact and not too many files.
- `search.cpp` / `search.h` are fairly readable.

Redovisning risk:

- Medium. BST is built by inserting shuffled data, so it may be reasonably balanced but is not the clear middle-element balanced tree described by the labb.
- Recursive binary search uses confusing end boundaries and may touch one-past-end.
- Full program has a lot of measurement code in `main.cpp`.

Code quality:

- Understandable, but some boundary and tree-shape risks.

Complexity:

- Linear `O(n)`.
- Binary intended `O(log n)`.
- BST average depends on shuffle, not guaranteed.
- Hash average `O(1)`.

## Ranking

| Rank | Friend | Why this rank | Simplicity | Instruction match | Redovisning risk |
|---|---|---|---|---|---|
| 1 | fillesten | Clearest one-day code, all four algorithms, balanced BST, timing and output. Main caveat is hash load factor. | High | High, with hash-load caveat | Low-medium |
| 2 | atemmel | Strongest compact algorithm implementation and good hash load, but more advanced C++ and missing/direct prime input issue. | Medium | High | Medium |
| 3 | Andre Nordlund | Clear comments and structure, but binary-search return bug and destructive hash search. | High | Medium | Medium-high |
| 4 | oscar fredriksson | Clean structure and balanced BST, but iterator bugs in linear/hash code. | Medium-high | Medium-high | Medium |
| 5 | typlias | Compact and has all methods, but tree balance and binary boundaries are less safe. | Medium | Medium | Medium |
| 6 | 1. adam | Good intended structure and hash load, but zip-only plus same serious bugs as Andre-style solution. | Medium | Medium | High |
| 7 | linsjb | Has all pieces, but BST degenerates and correctness checking is weak. | Medium | Medium-low | High |
| 8 | amar | Many components, but current main only clearly runs hash and code has lots of experiments. | Medium-low | Medium-low | High |
| 9 | taha | Ambitious but too complex and has boundary/load/search-value concerns. | Low-medium | Medium | High |
| 10 | basharlevin | Clear files, but BST stores index instead of prime value and binary search is not active. | Medium | Low-medium | High |
| 11 | jonas carlsson | No clear labb3 search solution found in inspected path. | Low | Low | High |

## Picks

Best overall inspiration:

- `fillesten`

Simplest implementation:

- `fillesten`

Most instruction-compliant implementation:

- `atemmel` for raw algorithm/data-structure choices, especially hash load.
- `fillesten` for easiest full redovisning package.

Best code to study if you only have one day:

- `fillesten`

## Why Fillesten Was Selected

Fillesten's solution is the safest study target because it has a direct file-to-concept mapping:

- `LinearSearch.cpp` is just linear search.
- `BinarySearch.cpp` is just binary search.
- `BinarySearchTree.cpp` builds and searches a balanced BST.
- `HashTable.cpp` builds and searches a chained hash table.
- `Generation.cpp` creates prime data.
- `TimeMeasure.cpp` measures and reports mean plus standard deviation.
- `main.cpp` connects the whole labb.

The main thing to remember for redovisning is the caveat:

- The hash table is easy to explain, but its size should ideally be `2 * primeVec.size()` to satisfy the instruction's "load below 50 percent" line. In the selected original code it is constructed with `primeVec.size()`, so the load is about 100 percent.
