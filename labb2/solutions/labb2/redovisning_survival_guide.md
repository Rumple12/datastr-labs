# Labb2 Redovisning Survival Guide

## What The Labb Is About

Labb2 is about sorting algorithms and performance measurement.

You are not only sorting numbers. You are comparing how different algorithms behave when the input changes.

The big question is:

> Does the measured runtime match the theoretical complexity?

## Data Structures / Algorithms Used

Main data structure:

- `std::vector<int>`

Algorithms:

- Insertion sort
- Selection sort
- Quicksort with right pivot
- Quicksort with median-of-three pivot
- `std::sort`

Input series:

- random
- ascending
- descending
- constant

Measurement helpers:

- timer from `<chrono>`
- average time
- standard deviation
- text output file

## Why It Works

The program works as an experiment:

1. Generate data.
2. Copy data into a test vector.
3. Start timer.
4. Sort test vector.
5. Stop timer.
6. Repeat several times.
7. Calculate average and standard deviation.
8. Save result.

The most important safety idea:

- Each timing sample must sort fresh data.
- If you sort the same vector again, it is already sorted and the measurement becomes misleading.

## Complexity In Beginner Language

### Insertion Sort

- Best case: `O(N)`
- Average/worst case: `O(N^2)`

Beginner explanation:

- If the list is already sorted, it only checks each element once.
- If the list is reversed, many elements must move left, so it becomes slow.

### Selection Sort

- Always `O(N^2)`

Beginner explanation:

- It always searches the rest of the list for the smallest value.
- It does not really care if the input is already sorted.

### Right-Pivot Quicksort

- Good/average case: `O(N log N)`
- Bad case: `O(N^2)`

Beginner explanation:

- If the pivot splits the list into two balanced parts, it is fast.
- If the pivot is always the smallest or largest value, it becomes badly unbalanced.

### Median-Of-Three Quicksort

- Usually closer to `O(N log N)` on sorted/reverse data than right-pivot quicksort.

Beginner explanation:

- It looks at first, middle, and last values and tries to choose a better pivot.

### `std::sort`

- Expected `O(N log N)`

Beginner explanation:

- This is the standard library sort. It is highly optimized and normally reliable.

## 10 Likely Teacher Questions And Short Answers

1. What is the goal of the labb?

Answer: To compare sorting algorithms with timing data and explain the results using complexity.

2. What does `N` mean?

Answer: The number of elements being sorted.

3. Why do we test four input types?

Answer: Some algorithms behave very differently depending on input order.

4. Why is insertion sort adaptive?

Answer: It does less work when data is already almost sorted.

5. Why is selection sort not adaptive?

Answer: It still scans for the minimum every time, even if the data is sorted.

6. What is partitioning in quicksort?

Answer: It moves smaller elements to one side of the pivot and larger elements to the other side.

7. Why is right-pivot quicksort bad for sorted input?

Answer: The pivot becomes an extreme value, giving one tiny side and one huge side.

8. What does median-of-three do?

Answer: It chooses a pivot from the first, middle, and last elements to improve balance.

9. Why use standard deviation?

Answer: To show how much the timing samples vary.

10. Why might `std::sort` be faster?

Answer: It is optimized library code and usually uses an adaptive/introspective strategy.

## Common Mistakes To Avoid

- Do not include data generation in timing.
- Do not sort the same already-sorted vector repeatedly.
- Do not say selection sort becomes fast on sorted data.
- Do not say quicksort is always `O(N log N)`.
- Do not forget the bad case for right-pivot quicksort.
- Do not confuse average time with standard deviation.
- Do not run the full benchmark live unless you know it finishes quickly.
- Do not rely on `plot.py` without checking its file path.

## Code Parts To Understand Deeply

For Taha's selected solution:

1. `main.cpp`

Understand the full experiment plan.

2. `testrun`

Understand how timing samples are created.

3. `dataGenerator.cpp`

Understand all four input types.

4. `insertionSort.cpp`

Be able to explain how one value moves left.

5. `selectionSort.cpp`

Be able to explain finding the minimum.

6. `quickSort.cpp`

Be able to explain `partition`, `quicksort`, and `medianOfThree`.

7. `saveData.cpp`

Understand average and standard deviation.

## Short Oral Version

> This labb compares sorting algorithms. The program generates random, ascending, descending, and constant integer vectors. Then it measures insertion sort, selection sort, right-pivot quicksort, median-of-three quicksort, and `std::sort`. For every input size it repeats the measurement several times, calculates average time and standard deviation, and saves the result.
>
> Insertion sort is fast on sorted data because it barely moves anything, but it is slow on reversed or random data. Selection sort is always quadratic because it searches for the minimum every round. Quicksort is usually `O(N log N)`, but right-pivot quicksort can become `O(N^2)` on sorted or reverse-sorted input. Median-of-three improves pivot choice by looking at the first, middle, and last values. `std::sort` is the optimized standard-library comparison.

## One-Day Study Plan

1. Read `solutions/labb2/instruction_compliance_checklist.md`.
2. Read Taha's `main.cpp`.
3. Learn the four input types in `dataGenerator.cpp`.
4. Trace insertion sort and selection sort by hand.
5. Trace `partition` in quicksort by hand.
6. Understand median-of-three with a sorted list like `[1, 2, 3, 4, 5]`.
7. Learn the complexity table.
8. Read `saveData.cpp`.
9. Practice explaining why full benchmark runs are slow.
10. Practice the short oral version twice.

