# Friend Solution Evaluation - labb2

## Friend submissions found

| Friend | Folder used for labb2 | Source files | Source lines | Data/report files |
|---|---|---:|---:|---:|
| 1. adam | `friends/1. adam/labb2` | 5 | 393 | 1 |
| amar | `friends/amar/DT046_Labs-master (1)/DT046_Labs-master/L2_amarildo` | 8 | 408 | 33 |
| atemmel | `friends/atemmel/datastructures-algorithms-master/datastructures-algorithms-master/lab2` | 5 | 400 | 18 |
| basharlevin | `friends/basharlevin/Algoritmer_DT046-main/Algoritmer_DT046-main/labb2` | 7 | 318 | 27 |
| fillesten | `friends/fillesten/DOA-main (1)/DOA-main/Lab2` | 10 | 518 | 46 |
| jonas carlsson | `friends/jonas carlsson/DoA-main/DoA-main/DoA-main/Labb2` | 12 | 560 | 2 |
| oscar fredriksson | `friends/oscar fredriksson/DT064G-master/DT064G-master/Labb2` | 5 | 344 | 40 |
| taha | `friends/taha/datastrukturer_algoritmer/labb2_c_taha` | 13 | 368 | 1 |
| typlias | `friends/typlias/DOA-master (1)/DOA-master/Labb2` | 4 | 378 | 16 |
| linsjb | `friends/linsjb/laborationer/laboration_2` | 7 | 718 | 1 |

Friends with no labb2-like solution found in this pass:

- Andre Nordlund
- isaac1209
- keppoloco

## Reviews

### Friend: Taha

Instruction compliance:

- Implements insertion sort, selection sort, right-pivot quicksort, median-of-three quicksort, and `std::sort`.
- Generates random, ascending, descending, and constant data.
- Runs all 20 combinations in active `main.cpp`.
- Calculates average time and standard deviation.
- Writes labelled results to `data.txt`.
- Has plotting support in `plot.py`, but the path is hard-coded.

Simplicity:

- Best balance of simple and complete.
- Each algorithm is in its own small file.
- `main.cpp` is long but mostly repeated calls to `testrun`.
- Function names are easy: `generateAscending`, `selectionSort`, `quicksort`, `saveData`.

Redovisning risk:

- Low to medium.
- The full run is slow, so do not depend on rerunning everything live.
- You must explain why quadratic sorts take much longer.
- You should mention that graph plotting may require path adjustment.

Code quality:

- Clear file structure.
- Correctness harness passed.
- Timing precision is coarse because it casts to milliseconds.
- Output format is simple but not as polished as separate files per algorithm.

Complexity:

- Selection sort: `O(N^2)` for all inputs.
- Insertion sort: `O(N)` on already sorted/constant-ish data, `O(N^2)` on random and descending data.
- Right-pivot quicksort: expected `O(N log N)` on random data, `O(N^2)` on already sorted/reverse/constant data.
- Median-of-three quicksort: intended to improve sorted/reverse cases, expected near `O(N log N)` in those cases.
- `std::sort`: expected `O(N log N)`.

### Friend: Fillesten

Instruction compliance:

- Implements all required sorting methods.
- Generates all four input types.
- Times all algorithms and writes separate result files.
- Includes `std::sort`.

Simplicity:

- Good structure: `Sorts`, `ListGeneration`, `TimeMeasure`, `FileManager`.
- More helper files than Taha.
- `main.cpp` is understandable but loops through generated vector groups.

Redovisning risk:

- Low to medium.
- Correctness harness passed and code compiled.
- More abstractions to explain than Taha.

Code quality:

- Strong modular separation.
- Good comments in headers.
- Some naming is Swedish/English mixed, but not too confusing.

Complexity:

- Same expected sorting complexities as Taha.

### Friend: Amar

Instruction compliance:

- Implements all required methods and has many existing result files and graphs.
- Data generation and reporting are separated.
- Sorting correctness harness passed.
- Compiles cleanly.

Simplicity:

- Algorithm files are readable.
- Existing `Test_results` are useful.

Redovisning risk:

- Medium.
- The active benchmark calls in `main.cpp` are commented out, so the compiled program currently does nothing.
- You would need to explain or uncomment those calls to regenerate data.

Code quality:

- Nice reporting helper.
- `calculate_stdev` divides by `data.size()` rather than `N - 1`, so it is population-style stdev, not sample stdev.

Complexity:

- Same expected sorting complexities.

### Friend: 1. adam

Instruction compliance:

- Implements insertion, selection, right-pivot quicksort, median-of-three quicksort.
- Has measurement code and data generators.
- Small correctness harness passed.

Simplicity:

- Algorithm implementations are understandable.
- `main.cpp` is not general: it only actively writes one selected output file/index.

Redovisning risk:

- Medium-high.
- Full original compile failed because `Generat.cpp` uses `time(NULL)` without including `<ctime>`.
- Only one selected benchmark is active at a time.

Code quality:

- A lot of commented-out attempts make it harder to explain.
- Uses pointer-to-vector style, which is slightly noisier for beginners.

Complexity:

- Same expected sorting complexities.

### Friend: Basharlevin

Instruction compliance:

- Implements the required algorithms and data generators.
- Runs the 20 combinations in active `main.cpp`.
- Has output files.
- Sorting correctness harness passed after forcing missing includes.

Simplicity:

- Very similar to Amar and fairly readable.

Redovisning risk:

- Medium-high.
- Original code did not compile as-is because it missed includes for `std::sort`/`std::setw`.
- That makes it less safe than Taha or Fillesten.

Code quality:

- Good function names.
- Missing headers are an avoidable practical risk.

Complexity:

- Same expected sorting complexities.

### Friend: linsjb

Instruction compliance:

- Implements all sorting methods and has data generation.
- Program is interactive, choosing one data type and one algorithm or all for that data type.
- Sorting harness passed.

Simplicity:

- Algorithm header `created_sorts.h` is readable.
- Overall project is larger and more abstract.

Redovisning risk:

- Medium-high.
- Full original compile failed because `data_generation.cpp` uses `std::sort` without including `<algorithm>`.
- The `Sorting` object keeps a member `result` vector that is not clearly reset between algorithm runs, which can mix outputs if multiple algorithm methods are called in sequence.

Code quality:

- Good template-based sorting functions.
- More advanced C++ than necessary for a one-day study plan.

Complexity:

- Same expected sorting complexities.

### Friend: Jonas Carlsson

Instruction compliance:

- Implements sorting and data generation.
- Compiles.
- Handles measurements and output.

Simplicity:

- Large `main.cpp` with repeated timing blocks.
- Harder to study quickly.

Redovisning risk:

- High.
- `QuickSortMedianOfThree` appears to call the ordinary `partitioning` function instead of `partitioningMedianOfThree`, so the median-of-three requirement is suspicious.
- Raw timing processing is more complicated to explain.

Code quality:

- Many repeated blocks.
- Some output handling exists, but the code is not beginner-friendly.

Complexity:

- Same intended complexities, but median-of-three implementation is uncertain.

### Friend: Oscar Fredriksson

Instruction compliance:

- Has all required algorithm names, data files, graphs, and a benchmark driver.
- Compiles.

Simplicity:

- Short and initially appealing.

Redovisning risk:

- High.
- Correctness harness showed both quicksort variants failed on small test cases.
- Pointer-based sorting is harder to explain safely.

Code quality:

- Good generated report/graph artifacts.
- But broken quicksort correctness is a serious issue.

Complexity:

- Intended complexities are standard, but correctness problems make it unsafe.

### Friend: Atemmel

Instruction compliance:

- Has generators, timing, sorting functions, and CSV outputs.
- Missing some generated data according to a comment in `main.cpp`.

Simplicity:

- Header-only algorithms are compact.
- Uses templates and iterators, which is elegant but less beginner-friendly.

Redovisning risk:

- High.
- Correctness harness showed both quicksort variants failed.
- Not a safe base for redovisning.

Code quality:

- Clean modern C++ style, but correctness matters more here.

Complexity:

- Intended complexities are standard, but failed quicksorts make it unsafe.

### Friend: Typlias

Instruction compliance:

- Has sorting algorithms and data files.
- Attempts to benchmark all required combinations.

Simplicity:

- `main.cpp` is short.
- `sort.cpp` is longer and more fragile.

Redovisning risk:

- Very high.
- Original compile failed due redeclaration of `std::ofstream out` in the same function.
- `main.cpp` creates the constant-data test using `decreasing(N)`, so that input category is wrong.
- Uses only one sample in `main.cpp`, while the labb asks for at least five.

Code quality:

- Too many practical risks for a one-day redovisning.

Complexity:

- Intended complexities are standard, but implementation issues dominate.

## Ranking

| Rank | Friend | Why this rank | Simplicity | Instruction match | Redovisning risk |
|---:|---|---|---|---|---|
| 1 | Taha | Compiles, active full benchmark flow, all sorting functions passed correctness tests, clear small files. | High | High | Low-medium |
| 2 | Fillesten | Compiles, correct, very structured, separate output files; slightly more helper code to explain. | Medium-high | High | Low-medium |
| 3 | Amar | Good algorithms and excellent existing results/graphs, but active `main.cpp` has benchmark calls commented out. | Medium-high | Medium-high | Medium |
| 4 | 1. adam | Algorithms passed small tests, but full original compile failed and only one measurement target is active. | Medium | Medium | Medium-high |
| 5 | Basharlevin | Good structure and algorithms passed after include workaround, but original code does not compile as-is. | Medium | Medium-high | Medium-high |
| 6 | linsjb | Sorting functions passed, but full compile failed and the result collection is more confusing. | Medium | Medium | Medium-high |
| 7 | Jonas Carlsson | Compiles, but median-of-three implementation is suspicious and code is long/repetitive. | Low-medium | Medium-low | High |
| 8 | Oscar Fredriksson | Has graphs and outputs, but quicksort variants failed correctness tests. | Medium | Low | High |
| 9 | Atemmel | Clean style, but quicksort variants failed correctness tests and some data is missing. | Medium | Low | High |
| 10 | Typlias | Compile failure, wrong constant input, and only one sample. | Medium | Low | Very high |

## Picks

- Best overall inspiration: Taha.
- Simplest safe implementation: Taha.
- Most instruction-compliant safe implementation: Taha.
- Best backup if you want nicer separated result files: Fillesten.
- Best existing graph/result artifact reference: Amar.
- Best code to study if you only have 1 day: Taha.

## Verification performed

Compilation:

- Taha compiled cleanly.
- Fillesten compiled cleanly.
- Amar compiled cleanly.
- Jonas compiled cleanly.
- Oscar compiled cleanly.
- Adam full original compile failed due missing `<ctime>`.
- Bashar full original compile failed due missing `<iomanip>` and `<algorithm>`.
- Linsjb full original compile failed due missing `<algorithm>`.
- Typlias compile failed due duplicate `std::ofstream out` declaration.

Correctness harness:

- Taha: all tested sorting variants OK.
- Fillesten: all tested sorting variants OK.
- Amar: all tested sorting variants OK on non-empty input.
- Adam: all tested sorting variants OK.
- Bashar: all tested sorting variants OK after forced include workaround.
- Linsjb: all tested sorting variants OK in header harness.
- Oscar: quicksort variants failed.
- Atemmel: quicksort variants failed.

