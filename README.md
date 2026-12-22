# Intelligent Task Scheduling System (C++)

## Project overview
This project implements a priority-based task scheduler and compares three ways to select the next task:

1. **Unsorted queue scan** — tasks are appended; selecting/removing the best task scans the collection.
2. **Sorted linked list** — tasks are inserted in priority order; the first task is removed.
3. **Binary max-heap** — tasks are stored in a heap; the root is the next task.

All approaches use the same policy: higher numeric priority runs first; when priorities are equal, the earlier arrival runs first (FIFO). This makes their results directly comparable.

## Functional requirements covered
- Add tasks with a name, unique ID, priority (1–10), and arrival order.
- Display pending tasks and their expected execution order.
- Execute the next task or all pending tasks.
- Keep an execution history.
- Compare the three structures on identical tasks and verify that they select the same task.
- Run a built-in speed race and a repeatable benchmark suite.

## Build and run (Windows, MinGW g++)
Open a terminal in this folder and run:

```bat
run.bat
```

Choose `1` to run the three-structure correctness test, `2` for the interactive scheduler, `3` for the benchmark, or `4` to compile all programs. The scripts require `g++` in PATH.

Manual compilation:

```bash
g++ -std=c++17 -O2 -Iinclude src/Test.cpp -o test
g++ -std=c++17 -O2 -Iinclude src/main.cpp -o TaskScheduler
g++ -std=c++17 -O2 -Iinclude src/benchmark.cpp -o Benchmark
```

Run the benchmark with an output path, for example `Benchmark results/benchmark_results.csv`.

## Complexity analysis
Let n be the number of pending tasks. The analysis assumes a standard dynamic array/vector, a doubly linked list, and a binary heap.

| Operation | Unsorted queue scan | Sorted linked list | Binary max-heap |
|---|---:|---:|---:|
| Insert / enqueue | O(1) amortized | O(n) | O(log n) |
| Peek highest priority | O(n) | O(1) | O(1) |
| Remove highest priority | O(n) | O(1) after scan-free front removal | O(log n) |
| Build by n repeated inserts | O(n) amortized | O(n²) | O(n log n) |
| Auxiliary/total storage | O(n) | O(n) | O(n) |

The unsorted vector's removal also shifts later elements, so its extraction is O(n). The sorted linked list's insertion must locate the correct position, so it is O(n). Heap operations follow the tree height, O(log n).

## Experimental protocol and results
The benchmark generator uses 100, 1,000, 10,000 and 100,000 tasks; Random, Sorted, Reverse and Repeated priority patterns; and five trials per completed case. It times the full workload (insert all tasks, then repeatedly remove the highest-priority task), excludes console output, and reports median and mean microseconds. The same generated task sequence is used for all approaches in each trial. `estimated_memory_bytes` is an estimate, not an operating-system peak-memory measurement: vector capacity × `sizeof(Task)` for vector-backed structures, and node-size estimate for the linked list.

The two O(n²) alternatives are deliberately skipped at 100,000 tasks because the complete insertion/extraction workload is impractical; the heap is benchmarked at that size. This is reported as a limitation rather than inventing measurements. See `results/benchmark_results.csv` for the raw results and the PNG charts for comparisons.

**Interpretation:** the binary max-heap is the recommended general-purpose approach for this workload because it supports both insertion and highest-priority removal in O(log n), and the benchmark data shows strong scaling at larger sizes. The sorted linked list offers O(1) removal but pays O(n) insertion and has pointer overhead. The unsorted queue has cheap insertion but O(n) selection/removal.

## Weighted decision matrix
Ratings are 1 (poor) to 5 (excellent). Weighted score = Σ(weight × rating / 5).

| Criterion | Weight | Unsorted scan | Sorted linked list | Binary max-heap |
|---|---:|---:|---:|---:|
| Execution efficiency | 30% | 1 | 2 | 5 |
| Memory efficiency | 20% | 4 | 2 | 4 |
| Scalability | 20% | 1 | 2 | 5 |
| Requirement suitability | 20% | 4 | 4 | 5 |
| Implementation complexity | 10% | 5 | 3 | 3 |
| **Weighted total / 5** | **100%** | **2.40** | **2.50** | **4.60** |

The matrix favors the heap for a changing priority queue with frequent extraction. Ratings are qualitative judgments informed by the complexity analysis and benchmark results; they are not additional measured values.

## Correctness
`src/Test.cpp` inserts the same four tasks into each implementation and checks the resulting order. Expected order is `B C D A`: B and C have equal top priority, so B arrives first. The interactive application also compares the selected task IDs across all three structures after each execution.

## Project structure
- `include/` — task definition and the three data structures.
- `src/main.cpp` — interactive scheduler.
- `src/Test.cpp` — basic cross-implementation correctness test.
- `src/benchmark.cpp` — reproducible benchmark generator and runner.
- `results/` — raw benchmark CSV, workbook and comparison charts.

## Submission items still to be supplied by the group
The source ZIP does not contain the final PDF report, 5–8 slide presentation, public GitHub repository URL, LinkedIn post URL, or screenshot of the published LinkedIn post. Add those to the final report/submission as required by the assignment. Include group members, registration numbers in the report (not in public posts), and each member's contribution. GitHub and LinkedIn publication must be completed by the group; this package does not claim those actions were done.


## Added submission documents
- `Project_Report.pdf` — report draft based on supplied source, CSV and project documentation.
- `Project_Presentation_6_Slides.pptx` — six-slide presentation.
- `results/Chart_Random_Median_ms.png` — chart generated directly from the supplied CSV.

## Final actions required from the group
Fill registration numbers and truthful individual contributions in the report. Publish the repository and LinkedIn post, then insert their verified URLs and the LinkedIn screenshot into the report. These external publication steps cannot be completed or truthfully marked complete by generating this ZIP.


## Confirmed Assignment 04 group (3 members)
- Muhammad Ubaid Ullah Khan — 015384/BSSE/F25
- Syed Shafi Ullah — 015517/BSSE/F25
- Abd Ullah — 015476/BSSE/F25
