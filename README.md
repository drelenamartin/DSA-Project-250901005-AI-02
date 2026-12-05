# Text Editor Buffer Engine
Course: 209111 - Data Structures, Fall 2026
Institute: Institute of Space Technology, Department of Computing
Student:Warisha Bukhari | Reg. No: 250901005 | Section: AI02
Instructor: Hashim Ayub

## Problem Statement

Text editors must insert and delete characters in the middle of large documents without lag. The data structure that stores the text decides whether an edit costs O(1) or O(n). This project implements three text buffers from scratch in C++ and runs identical, seeded edit workloads on each: local typing, scattered random edits, and mixed editing, with undo/redo. It measures execution time (ms) and peak memory (MB) as the document grows, and concludes which structure is best, which is worst, and where the winner changes.

## Data Structures Compared

| # | Structure | Role | Expected strength | Expected weakness |
|---|---|---|---|---|
| 1 | Dynamic Array | Baseline | Compact memory, O(1) indexing | O(n) shifting on middle edits |
| 2 | Doubly Linked List (with cursor) | Intermediate | O(1) edit at the cursor | O(n) jumps, high memory per character |
| 3 | Gap Buffer | Optimized | O(1) local edits, compact memory | Cost grows with gap-move distance |

All core logic (resizing, node linking, gap movement) is written from scratch. No standard containers are used in the buffers.

## Operations

Insert character, delete character, move cursor, jump to position, undo, redo.

## Dataset and Scale

- Base documents: real books from Project Gutenberg (up to 200,000+ characters)
- Edit workloads: seeded generator producing 100,000+ operations per run
- Input sizes: N = 10k, 25k, 50k, 100k, 200k characters
- Workloads: local typing, scattered edits, mixed (about 80% local, 20% random jumps)

## Repository Structure

```
src/           Buffer implementations and the TextBuffer interface
data_scripts/  Book download and edit-sequence generator
benchmarks/    Benchmark harness and CSV results
tests/         Unit tests
report/        Technical report (PDF) and plots
```

## Build and Run

Requires g++ with C++17 support.

```
g++ -std=c++17 -Wall src/DynamicArrayBuffer.cpp tests/test_array.cpp -o test_array.exe
test_array.exe
```

More build commands will be added as each structure is implemented.

## Benchmark Summary

*To be filled after the benchmarks are run.*

| N | Dynamic Array (ms) | Linked List (ms) | Gap Buffer (ms) |
|---|---|---|---|
| 10k | - | - | - |
| 25k | - | - | - |
| 50k | - | - | - |
| 100k | - | - | - |
| 200k | - | - | - |

## Progress

- [x] Repository structure
- [x] TextBuffer interface
- [ ] Dynamic Array
- [ ] Doubly Linked List
- [ ] Gap Buffer
- [ ] Undo/Redo
- [ ] Data scripts
- [ ] Benchmark harness
- [ ] Qt GUI
- [ ] Technical report

## AI and Reference Declaration

AI assistance was used for guidance and code review. All code was reviewed and understood by the author. Datasets come from Project Gutenberg (public domain).