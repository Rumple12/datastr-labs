# Selected Friend Code Guide - labb2

## 1. Selected Solution

Selected friend: Taha

Folder path:
`friends/taha/datastrukturer_algoritmer/labb2_c_taha`

Important files:

- `main.cpp` - runs the benchmark plan.
- `dataGenerator.h` / `dataGenerator.cpp` - creates the four input types.
- `insertionSort.h` / `insertionSort.cpp` - insertion sort.
- `selectionSort.h` / `selectionSort.cpp` - selection sort.
- `quickSort.h` / `quickSort.cpp` - both quicksort variants.
- `saveData.h` / `saveData.cpp` - calculates average/stdev and writes results.
- `plot.py` - optional plotting helper.
- `CMakeLists.txt` - project file.

Why this solution was selected:

- It compiles as-is.
- The sorting functions passed correctness tests.
- It actively runs the full labb idea: 5 algorithms x 4 input types.
- The files are separated by responsibility.
- Function names are clear and beginner-friendly.
- There is not much advanced C++ magic.

Main caveats:

- Full benchmark runtime is slow.
- Output is stored in one `data.txt`.
- Timing precision is coarse because timing is converted to milliseconds.
- `plot.py` may need path adjustment if used.

## 2. Labb Instruction Match

The labb asks for:

1. Implement insertion sort.
2. Implement selection sort.
3. Implement quicksort with right pivot.
4. Implement quicksort with median-of-three pivot.
5. Compare with `std::sort`.
6. Generate random, increasing, decreasing, and constant input.
7. Time the sorting step.
8. Use several samples per measurement point.
9. Save results with average time and standard deviation.
10. Make graphs and explain the complexity.

Where Taha handles each requirement:

| Requirement | Where in code | Notes |
|---|---|---|
| Insertion sort | `insertionSort.cpp` | Simple standard insertion sort. |
| Selection sort | `selectionSort.cpp` | Simple standard selection sort. |
| Right-pivot quicksort | `quickSort.cpp`, `quicksort(..., false)` | Uses `high` as pivot. |
| Median-of-three quicksort | `quickSort.cpp`, `quicksort(..., true)` | Calls `medianOfThree`. |
| `std::sort` | `main.cpp`, `SORT_STL` branch | Uses `std::sort(testData.begin(), testData.end())`. |
| Random input | `dataGenerator.cpp`, `generateRandom` | Uniform random values from `1` to `size`. |
| Increasing input | `dataGenerator.cpp`, `generateAscending` | Values `1..size`. |
| Decreasing input | `dataGenerator.cpp`, `generateDescending` | Values `size..1`. |
| Constant input | `dataGenerator.cpp`, `generateConstant` | Repeated fixed value. |
| Timing | `testrun` in `main.cpp` | Starts clock immediately before sorting. |
| Samples | `testrun` in `main.cpp` | Default `samples = 10`. |
| Mean/stdev | `saveData.cpp` | `saveData` and `calculateStdDev`. |
| Data reporting | `saveData.cpp` | Appends to `data.txt`. |
| Plotting | `plot.py` | Exists, but path is hard-coded. |

## 3. Data Flow

Step by step:

1. Program starts in `main.cpp`.
2. `main` creates a `dataGenerator` object.
3. For each algorithm group, `main` creates the required input vectors:
   - ascending,
   - constant,
   - descending,
   - random.
4. `main` chooses an enum value, for example `SORT_SELECTION`.
5. `main` calls `testrun(data, method, order, chunksize, intervals)`.
6. `testrun` writes method/order labels using `saveMethod`.
7. For each input size, `testrun` copies part of the original data into `testData`.
8. The timer starts.
9. The selected sorting algorithm sorts `testData`.
10. The timer stops.
11. The measured time is stored in `sortingTimes`.
12. After all samples for that size are measured, `saveData` calculates:
    - average time,
    - standard deviation.
13. `saveData` appends the result row to `data.txt`.
14. The same pattern repeats for the next size, next input order, and next algorithm.

Important idea:

- The original generated data is not sorted directly.
- Each sample gets a fresh copied `testData`.
- That avoids the common mistake of timing a sort on data that was already sorted by the previous sample.

## 4. Function-By-Function Explanation

### `main()`

What it does:

- Creates input data and calls benchmarks for all required algorithms.

Input:

- No user input.

Return value:

- `0` when done.

Why it exists:

- It is the experiment plan for the labb.

How it connects:

- Calls data generation, `testrun`, sorting functions, and saving functions.

### `testrun(std::vector<int>& data, SORTING_METHOD method, std::string order, int chunksize, int intervals, int samples)`

What it does:

- Measures one algorithm on one input order for several input sizes.

Input parameters:

- `data`: the large generated data vector.
- `method`: which sort to run.
- `order`: text label like `"ascending"` or `"random"`.
- `chunksize`: how much `N` grows each step.
- `intervals`: how many different input sizes to test.
- `samples`: how many measurements per input size.

Return value:

- None. It writes results through `saveData`.

Why it exists:

- It avoids writing separate timing code for every algorithm/input combination.

How it connects:

- It is the bridge between `main`, the sorting functions, and `saveData`.

### `dataGenerator::generateAscending(std::vector<int>& data, int size)`

What it does:

- Fills `data` with `1, 2, 3, ... size`.

Why it exists:

- The labb requires monotonically increasing input.

### `dataGenerator::generateDescending(std::vector<int>& data, int size)`

What it does:

- Fills `data` with `size, size-1, ..., 1`.

Why it exists:

- The labb requires monotonically decreasing input.

### `dataGenerator::generateConstant(std::vector<int>& data, int value, int size)`

What it does:

- Fills `data` with the same number repeated.

Why it exists:

- The labb requires constant-value input.

### `dataGenerator::generateRandom(std::vector<int>& data, int size)`

What it does:

- Fills `data` with random values.

Why it exists:

- The labb requires random input.

### `insertionSort(std::vector<int>& data)`

What it does:

- Sorts by taking one element at a time and inserting it into the already sorted left side.

Input:

- A vector of integers.

Return value:

- None. It changes the vector directly.

Why it exists:

- Required labb algorithm.

How it connects:

- Called from `testrun` when method is `SORT_INSERTION`.

Complexity:

- Best case `O(N)` when data is already sorted.
- Worst/average case `O(N^2)`.

### `selectionSort(std::vector<int>& data)`

What it does:

- Repeatedly finds the smallest remaining element and swaps it into the next position.

Input:

- A vector of integers.

Return value:

- None. It changes the vector directly.

Why it exists:

- Required labb algorithm.

How it connects:

- Called from `testrun` when method is `SORT_SELECTION`.

Complexity:

- `O(N^2)` for all input types.

### `medianOfThree(std::vector<int>& data, int low, int high)`

What it does:

- Looks at the left, middle, and right values.
- Rearranges them so the median can be used as pivot.
- Returns the index of the median value.

Input:

- Vector plus low/high indexes.

Return value:

- The middle index after ordering the three candidate values.

Why it exists:

- To avoid the worst pivot choice for sorted or reverse-sorted data.

How it connects:

- Called from `partition` when median-of-three quicksort is selected.

### `partition(std::vector<int>& data, int low, int high, bool useMedianOfThree)`

What it does:

- Chooses a pivot.
- Moves smaller/equal elements to the left.
- Moves larger elements to the right.
- Puts the pivot in its final sorted position.

Input:

- Vector, low/high bounds, and whether to use median-of-three.

Return value:

- The final pivot index.

Why it exists:

- Partitioning is the core operation in quicksort.

How it connects:

- Called from `quicksort`.

### `quicksort(std::vector<int>& data, int low, int high, bool useMedianOfThree)`

What it does:

- Recursively sorts the left and right sides around a pivot.

Input:

- Vector, low/high indexes, and pivot strategy.

Return value:

- None. It changes the vector directly.

Why it exists:

- Required labb algorithm, both right pivot and median-of-three variant.

How it connects:

- Called from `testrun` for `SORT_QUICKSORT` and `SORT_MO3`.

Complexity:

- Usually `O(N log N)` with good pivots.
- Can become `O(N^2)` with bad pivots.

### `calculateStdDev(std::vector<float>& sortingTimes, float averageTime)`

What it does:

- Measures how spread out the sample times are.

Input:

- All measured times for one input size.
- The average time.

Return value:

- Standard deviation.

Why it exists:

- The labb asks for error limits / standard deviation.

### `saveData(int elementcount, std::vector<float>& sortingTimes)`

What it does:

- Calculates average and standard deviation.
- Appends one result line to `data.txt`.
- Prints the same result to the terminal.

Input:

- Number of elements and measured times.

Return value:

- None.

Why it exists:

- It handles data reporting.

### `saveMethod(std::string sortingMethod, std::string dataOrder)`

What it does:

- Writes labels to `data.txt` before a measurement series.

Input:

- Sorting method name and input order name.

Return value:

- None.

Why it exists:

- Makes the output file readable.

## 5. Testing Plan

### Compile test

Run from Taha's labb2 folder:

```powershell
g++ -std=c++17 main.cpp dataGenerator.cpp insertionSort.cpp selectionSort.cpp quickSort.cpp saveData.cpp -o build_test\taha_labb2.exe
```

Expected:

- It compiles successfully.

### Small correctness test

Use these sample vectors:

- `{5, 1, 3, 3, 0, -2}`
- `{1, 2, 3, 4, 5}`
- `{5, 4, 3, 2, 1}`
- `{7, 7, 7, 7}`
- `{2}`

Expected:

- Each sorting function should produce sorted ascending output.

Verified:

- Insertion sort: OK.
- Selection sort: OK.
- Right-pivot quicksort: OK.
- Median-of-three quicksort: OK.
- `std::sort`: OK.

### Normal benchmark case

Run a reduced benchmark if you want a quick practice run:

- Pick one algorithm and one input type.
- Use small chunks, for example `chunksize = 1000`, `intervals = 3`, `samples = 3`.

Expected:

- `data.txt` gets method/order labels and result rows.

### Edge case

Constant input:

- All values are the same.

Expected:

- All algorithms should still finish and leave the vector sorted.
- Right-pivot quicksort can be slow because the pivot is not useful.

### Larger input case

Use the original benchmark sizes in `main.cpp`.

Expected:

- Program can take a long time.
- Quadratic algorithms dominate runtime.
- Data is appended to `data.txt`.

## 6. Redovisning Explanation Script

Here is a clear oral script:

> This labb compares sorting algorithms on different kinds of input. I use insertion sort, selection sort, quicksort with right pivot, quicksort with median-of-three pivot, and `std::sort`.
>
> The program first generates four data types: ascending, descending, constant, and random. For each algorithm and data type, it calls `testrun`. That function copies a fresh part of the original data before every timing sample. This is important because otherwise I might accidentally sort data that was already sorted by a previous run.
>
> The timing starts immediately before the sort function and stops immediately after it. Then the measured time is stored. After all samples for one input size are done, the program calculates average time and standard deviation and writes them to `data.txt`.
>
> Insertion sort works by inserting each new element into the sorted left part. It is fast when the data is already sorted, about `O(N)`, but can be `O(N^2)` for random or reversed data. Selection sort always searches for the minimum remaining element, so it is `O(N^2)` for all input types.
>
> Quicksort works by partitioning around a pivot and recursively sorting the two sides. With good pivots it is about `O(N log N)`, but with bad pivots it can become `O(N^2)`. The right-pivot version is bad for already sorted or reverse-sorted input. The median-of-three version tries to choose a better pivot by looking at the left, middle, and right values.
>
> `std::sort` is the standard library comparison. It is usually very optimized and expected to behave around `O(N log N)`.

## 7. Likely Teacher Questions

1. What is the purpose of labb2?

Answer: To compare sorting algorithms experimentally and relate measurements to theoretical complexity.

2. Which sorting algorithms are tested?

Answer: Insertion sort, selection sort, right-pivot quicksort, median-of-three quicksort, and `std::sort`.

3. What input types are tested?

Answer: Random, ascending, descending, and constant data.

4. Why copy data before each timing sample?

Answer: So each sample sorts the same kind of unsorted/original input, not data already sorted by a previous run.

5. Why is insertion sort fast on sorted data?

Answer: The inner loop almost never moves elements, so it becomes close to linear time.

6. Why is selection sort always slow?

Answer: It always scans the remaining unsorted part to find the minimum, regardless of input order.

7. Why can right-pivot quicksort be bad on sorted data?

Answer: The last element becomes a terrible pivot, so the partition becomes unbalanced.

8. What does median-of-three improve?

Answer: It tries to choose a more balanced pivot using the first, middle, and last values.

9. What does standard deviation show?

Answer: It shows how much the timing samples vary around the average.

10. Why can measured results differ from Big-O theory?

Answer: Big-O ignores constants, caching, function call overhead, timer precision, and hardware effects.

## 8. One-Day Study Order

1. Read the labb checklist first.
2. Read `main.cpp` to understand the experiment flow.
3. Read `dataGenerator.cpp` to understand the four input types.
4. Read `insertionSort.cpp` and trace it on `[3, 1, 2]`.
5. Read `selectionSort.cpp` and trace it on `[3, 1, 2]`.
6. Read `quickSort.cpp`, focusing on `partition` first.
7. Read `medianOfThree` and understand why it helps sorted/reverse data.
8. Read `saveData.cpp` to understand mean and standard deviation.
9. Memorize the expected complexities.
10. Practice the redovisning script out loud.

## Parts You Must Understand Deeply

- What the four input types are.
- Why the program copies data before timing.
- Why insertion sort is adaptive.
- Why selection sort is not adaptive.
- What partition does in quicksort.
- Why pivot choice matters.
- What average time and standard deviation mean.
- Why the full benchmark can be slow.

