# Data Structures and Algorithms in C

A beginner-oriented collection of C examples and practice programs. The goal is
to understand the data structure, trace the algorithm, and compile and run the
implementation—not just copy the output.

## Getting started

Install a C compiler such as GCC, then compile an individual C file from the
repository root:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 DSA-In-C/linear_binary_search.c -o search
./search
```

On Windows, run the generated executable as search.exe. If GCC is not on your
PATH, install a toolchain such as MinGW-w64 and reopen the terminal.

## Interview practice: arrays and sorting

The `DSA-In-C/Interview_Questions/` folder contains ten standalone C solutions.
Each file includes the problem, an example, and time/space complexity.

| # | Problem | Key idea | Complexity |
|---|---|---|---|
| 1 | Reverse an array | Two pointers, swap from both ends | O(n) time, O(1) space |
| 2 | Find second-largest distinct value | Track largest and runner-up in one pass | O(n), O(1) |
| 3 | Rotate array right by k | Three reversals | O(n), O(1) |
| 4 | Move zeroes to the end | Write pointer; preserve non-zero order | O(n), O(1) |
| 5 | Remove duplicates from sorted array | Slow/fast pointers | O(n), O(1) |
| 6 | Merge two sorted arrays | Two pointers | O(n + m), O(n + m) |
| 7 | Bubble sort | Adjacent swaps with early exit | O(n²) worst, O(1) |
| 8 | Selection sort | Select the minimum for each position | O(n²), O(1) |
| 9 | Insertion sort | Insert each value into the sorted prefix | O(n²) worst, O(1) |
| 10 | Maximum subarray sum | Kadane's algorithm | O(n), O(1) |\n| 11 | Merge sort | Divide, recursively sort halves, then merge | O(n log n), O(n) |

Compile any example from the repository root, replacing the filename and output
name as needed:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 DSA-In-C/Interview_Questions/01_reverse_array.c -o reverse
./reverse
```

On Windows, run `reverse.exe`. These examples use fixed sample arrays so you
can focus on tracing the algorithm first. Change the sample values to practise
empty/single-element cases, duplicates, negative values, already-sorted input,
and reverse-sorted input. Binary search requires sorted data; the separate
`linear_binary_search.c` lesson demonstrates that precondition.

## Current practice topics

| Topic / example | File | What to practise |
|---|---|---|
| Linear vs binary search | `DSA-In-C/linear_binary_search.c` | Search preconditions, first matching index, comparison counts |
| Linked-list examples | `DSA-In-C/Linked List.txt` and related C programs | Nodes, links, traversal, insertion and deletion |
| Stack applications | `DSA-In-C/Stack(Format).cpp` | LIFO behavior and stack operations |
| Queue and scheduling examples | `DSA-In-C/call_center.c`, `DSA-In-C/printer_jobs.c`, `DSA-In-C/bank_token.c` | FIFO behavior and real-world queue modelling |
| Trees | `DSA-In-C/familytree.c` | Parent/child relationships and traversal concepts |

Some files are C++ or prebuilt Windows executables; check the file extension
before choosing a compiler. Prefer compiling source files yourself rather than
depending on committed binaries.

## Search lesson: when should I use each one?

- **Linear search — O(n):** use it when the array may be unsorted, or when the
  collection is small. It checks values one by one.
- **Binary search — O(log n):** use it only when the data is already sorted in
  ascending order. Each comparison eliminates roughly half the remaining
  search range.
- Both algorithms in the current example return the first matching index.
  Binary search does not sort the input for you.

For the search program, try these cases: target at the first position, target
at the last position, duplicate values, a missing target, one element, and an
unsorted array. Compare the reported comparison counts.

## Suggested learning order

1. Arrays and strings
2. Searching and sorting
3. Pointers, structures, and dynamic memory
4. Linked lists
5. Stacks and queues
6. Trees and traversals
7. Graphs and graph algorithms
8. Time and space complexity; mixed practice problems

## Contribution and quality expectations

- Keep examples small and compile them as standalone programs where practical.
- Use standard C (C11 unless a file documents otherwise).
- Compile with warnings enabled: `-Wall -Wextra -Wpedantic`.
- Validate empty input, invalid input, boundary indexes, and duplicate values.
- Explain each algorithm's preconditions and time/space complexity in comments
  or the accompanying lesson notes.
- Do not commit generated executables unless a specific lesson requires them.
