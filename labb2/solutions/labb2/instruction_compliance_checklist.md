# Labb2 Instruction Compliance Checklist

CURRENT_LABB: labb2

## Instruction files found

- `labbs/labb2/labb2-instruction/sort.pdf`
  - Main lab assignment: analysis of sorting algorithms.
- `labbs/labb2/labb2-instruction/Sortering_ VT2026 ... .pdf`
  - Sorting lecture/labb page: comparison sorting, selection sort, insertion sort, quicksort, median of three.
- `labbs/labb2/labb2-instruction/Quicksort enligt oss (och labb 2)_ VT2026 ... .pdf`
  - Required quicksort details: right pivot, partitioning, median-of-three pivot idea.
- `labbs/labb2/labb2-instruction/Tips infor labb 2_ VT2026 ... .pdf`
  - Practical lab tips: program structure, algorithm/input combinations, timing precision, error analysis.
- `labbs/labb2/labb2-instruction/lab2_zip.zip`
  - Zip copy of the instruction material.

## What labb2 requires

- Compare comparison-based sorting algorithms.
- Implement the sorting algorithms yourself where required:
  - insertion sort,
  - selection sort,
  - quicksort with rightmost element as pivot,
  - quicksort with median-of-three pivot.
- Compare against `std::sort`.
- Generate four input series:
  - random data,
  - monotonically increasing data,
  - monotonically decreasing data,
  - constant value data.
- Time sorting only. Data generation should not be included in timing.
- Use enough samples per measurement point. The instruction says at least 5 samples.
- Record data in a simple text format.
- For each measurement point, record at least:
  - sorting method,
  - input size `N`,
  - time,
  - preferably mean time,
  - standard deviation,
  - number of samples.
- Use graphing/plotting for redovisning/reporting.
- Explain the graphs and connect measured behavior to expected complexity.
- Discuss why theory and real measurements can differ.

## Selected solution

Selected friend: Taha

Folder:
`friends/taha/datastrukturer_algoritmer/labb2_c_taha`

## Compliance checklist for Taha

| Requirement | Status | Evidence / notes |
|---|---|---|
| Insertion sort | Yes | `insertionSort.cpp` implements insertion sort. |
| Selection sort | Yes | `selectionSort.cpp` implements selection sort. |
| Quicksort with right pivot | Yes | `quickSort.cpp`, `quicksort(..., false)` uses `high` as pivot. |
| Quicksort median-of-three | Yes | `quickSort.cpp`, `quicksort(..., true)` chooses pivot with `medianOfThree`. |
| `std::sort` comparison | Yes | `main.cpp` has `SORT_STL` branch and calls `std::sort`. |
| Random data | Yes | `dataGenerator.cpp`, `generateRandom`. |
| Increasing data | Yes | `dataGenerator.cpp`, `generateAscending`. |
| Decreasing data | Yes | `dataGenerator.cpp`, `generateDescending`. |
| Constant data | Yes | `dataGenerator.cpp`, `generateConstant`. |
| Runs all 20 method/input combinations | Yes | `main.cpp` calls `testrun` for 5 methods x 4 input orders. |
| At least 5 samples | Yes | `testrun` default is 10 samples. |
| Measures only sorting step | Mostly yes | Data is copied before timing; timing starts immediately before sorting. Copying is outside the timed section. |
| Mean time | Yes | `saveData.cpp` calculates average time. |
| Standard deviation | Yes | `saveData.cpp`, `calculateStdDev`. |
| Data reporting | Yes | `saveData.cpp` appends results to `data.txt`. |
| Plotting support | Partial | `plot.py` exists, but it is hard-coded to `cmake-build-debug/data.txt` and may need path adjustment. |
| Easy to compile | Yes | Compiled with `g++ -std=c++17 main.cpp dataGenerator.cpp insertionSort.cpp selectionSort.cpp quickSort.cpp saveData.cpp`. |
| Sorting correctness | Yes for tested cases | Small harness confirmed all five sorting paths sorted random, sorted, reverse, duplicate, and single-element vectors. |
| Full benchmark runtime | Slow | Full run exceeded a 45-second smoke run because it includes repeated quadratic sorts. This is expected, but do not run it casually during redovisning prep. |

## Main caveats to understand

1. The full benchmark takes time. This is normal because insertion sort and selection sort are `O(N^2)`.
2. `main.cpp` uses different chunk sizes for different algorithms/data orders to keep runtime manageable.
3. Timing is stored in milliseconds after `duration_cast<std::chrono::milliseconds>`, so very fast runs can lose precision.
4. `plot.py` uses a hard-coded file path and may need adjustment if used.
5. All output goes into one `data.txt`, separated by `Method:` and `order:` labels.

## Quick correctness checks performed

- Taha's sorting functions compiled cleanly.
- The following functions sorted small test cases correctly:
  - `insertionSort`
  - `selectionSort`
  - `quicksort(..., false)`
  - `quicksort(..., true)`
  - `std::sort`

## Best backup solution

Backup: Fillesten

Folder:
`friends/fillesten/DOA-main (1)/DOA-main/Lab2`

Why backup:

- Compiles cleanly.
- Sorting harness passed.
- Has clean helper modules for generation, sorting, timing, and file output.
- Slightly more moving parts than Taha, so it is a little harder to explain in one day.

