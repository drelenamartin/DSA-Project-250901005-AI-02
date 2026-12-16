# Text Editor Buffer Engine

**Course:** 209111 - Data Structures, Fall 2026 | Institute of Space Technology, Department of Computing
**Student:** Warisha Bukhari | **Reg. No:** 250901005 | **Section:** AI02 | **Instructor:** Hashim Ayub

## Problem Statement

Text editors must insert and delete characters in the middle of large documents without lag. The structure that stores the text decides whether an edit costs O(1) or O(n). This project implements three text buffers from scratch in C++17 and runs identical, seeded edit workloads on each (local typing, scattered edits, mixed), with undo/redo. It measures time (ms) and peak memory (MB) for N = 10k to 200k characters and concludes which structure is best, which is worst, and why.

## Data Structures Compared

| # | Structure | Role | Strength | Weakness |
|---|---|---|---|---|
| 1 | Dynamic Array | Baseline | Compact, O(1) indexing | O(n) shift on every middle edit |
| 2 | Doubly Linked List (with cursor) | Intermediate | O(1) edit at the cursor | O(n) jumps, 24 bytes per character |
| 3 | Gap Buffer | Optimized | O(1) local edits, compact | Jump cost grows with distance |

All buffers share one interface (`src/TextBuffer.h`) and are written from scratch. Undo/redo uses two from-scratch stacks.

## Dataset and Workloads

- Base text: *Pride and Prejudice* (Project Gutenberg #1342, public domain), saved as `data/book.txt` (not committed, see `.gitignore`).
- Sizes: N = 10k, 25k, 50k, 100k, 200k characters; 100,000 operations per run (seed 2026).
- **Local:** jump to the middle, then 65% insert, 25% backspace, 10% small cursor move.
- **Scattered:** every edit is preceded by a random jump.
- **Mixed:** 80% local edits, 20% random jumps.
- Method: 1 warm-up and 5 timed runs, median reported. Correctness check: all three structures must end with identical text.

## Repository Structure

```
src/         Buffers, TextBuffer interface, undo/redo
Benchmarks/  Workload generator, benchmark harness, results.csv
Tests/       Unit tests for every structure
Reports/     Technical report (PDF) and charts
data/        book.txt (download from gutenberg.org, not committed)
```

## Build and Run

Requires g++ with C++17 (tested with MSYS2 UCRT64, GCC 16.2.0). Run from the repo root.

```
# Unit tests (example: gap buffer)
g++ -std=c++17 src/GapBuffer.cpp Tests/test_gap.cpp -o test_gap.exe
./test_gap.exe

# Undo/redo tests
g++ -std=c++17 src/DynamicArrayBuffer.cpp src/LinkedListBuffer.cpp src/GapBuffer.cpp src/UndoRedo.cpp Tests/test_undo.cpp -o test_undo.exe
./test_undo.exe

# Full benchmark (writes Benchmarks/results.csv, takes several minutes)
g++ -std=c++17 -O2 -static src/DynamicArrayBuffer.cpp src/LinkedListBuffer.cpp src/GapBuffer.cpp Benchmarks/Workload.cpp Benchmarks/benchmark.cpp -o benchmark.exe
./benchmark.exe 5

# Quick benchmark (1 run, sizes up to 25k)
./benchmark.exe 1 25000
```

## Benchmark Summary

Median time in ms for 100,000 operations (Ryzen 3 PRO 3300U, 8 GB RAM, Windows 10 Pro, `-O2`). Full data: `Benchmarks/results.csv`.

| Workload | N | Array | Linked List | Gap Buffer |
|---|---|---|---|---|
| Local | 10k | 12.8 | 8.2 | **1.0** |
| Local | 25k | 30.9 | 8.6 | **1.0** |
| Local | 50k | 60.3 | 8.6 | **1.0** |
| Local | 100k | 161.8 | 8.8 | **1.1** |
| Local | 200k | 337.2 | 11.3 | **1.0** |
| Scattered | 10k | 14.7 | 1838.0 | **11.0** |
| Scattered | 25k | 26.8 | 2978.8 | **21.3** |
| Scattered | 50k | 51.4 | 4335.8 | **35.1** |
| Scattered | 100k | 102.1 | 27295.4 | **71.4** |
| Scattered | 200k | 200.8 | 37450.3 | **100.9** |
| Mixed | 10k | 19.2 | 647.5 | **5.3** |
| Mixed | 25k | 31.4 | 948.4 | **7.4** |
| Mixed | 50k | 56.1 | 1265.8 | **12.1** |
| Mixed | 100k | 105.3 | 5047.0 | **20.9** |
| Mixed | 200k | 205.4 | 15263.7 | **40.9** |

Peak memory at N = 200k (mixed): Array 0.38 MB, Gap Buffer 0.38 MB, Linked List 5.31 MB.

## Verdict

- **Best: Gap Buffer.** Fastest in all 15 configurations; flat ~1 ms on local typing.
- **Worst: Doubly Linked List.** 23x to 267x slower than the array on scattered and mixed edits, and 8x to 16x more memory.
- **Crossover:** the winner depends on the workload mix. The list beats the array on pure local typing, but with 20% random jumps it becomes 23x to 74x slower.
- See the technical report in `Reports/` for the Big-O analysis, charts and limitations.

## Progress

- [x] TextBuffer interface
- [x] Dynamic Array, Doubly Linked List, Gap Buffer (all tested)
- [x] Undo/redo with two stacks
- [x] Seeded workload generator
- [x] Benchmark harness and results
- [x] Technical report
- [ ] Interactive CLI driver
- [ ] Release tag v1.0-final

## AI and Reference Declaration

An AI assistant (Claude by Anthropic) was used for project guidance, code drafting and debugging. All code was compiled, run and tested by the author, and all results come from the author's own benchmark runs. Dataset: Project Gutenberg #1342 (public domain).