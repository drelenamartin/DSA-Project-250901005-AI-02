# Text Editor Buffer Engine

A C++17 implementation and performance comparison of three text-buffer data structures: **Dynamic Array, Doubly Linked List, and Gap Buffer**. This project explores how data structure selection affects text-editing performance under different workloads, with an additional interactive text editor supporting cursor operations and undo/redo.

**Course:** 209111 – Data Structures, Fall 2026

**Institute:** Institute of Space Technology, Department of Computing

**Student:** Warisha Bukhari

**Registration No.:** 250901005

**Section:** AI02

**Instructor:** Hashim Ayub
---

## 1. Problem Statement

Text editors frequently insert and delete characters at different positions in a document. The underlying data structure determines how efficiently these operations can be performed.

This project implements three text-buffer structures from scratch in C++17 and compares their performance using identical, seeded workloads:

1. Dynamic Array
2. Doubly Linked List with cursor
3. Gap Buffer

The benchmark evaluates local, scattered, and mixed editing patterns for document sizes ranging from 10,000 to 200,000 characters. Execution time and peak memory usage are measured, while correctness is verified by comparing the final text produced by all three structures.

The project also includes an interactive CLI application and an undo/redo mechanism implemented using two stacks.

## 2. Data Structures Compared

| Data Structure | Strength | Limitation |
|---|---|---|
| Dynamic Array | Compact storage and O(1) indexing | O(n) shifting for middle edits |
| Doubly Linked List | O(1) insertion/deletion at an existing cursor node | O(n) cursor jumps and higher memory overhead |
| Gap Buffer | Efficient local editing and compact storage | Cursor movement across distant positions can be expensive |

All three buffers implement a common interface defined in `src/TextBuffer.h`. The undo/redo functionality uses two custom stacks.

## 3. Dataset and Benchmark Methodology

**Dataset:** Pride and Prejudice, Project Gutenberg #1342 (public domain). The source text is stored locally as `data/book.txt` and is not committed to the repository.

**Document sizes:** 10k, 25k, 50k, 100k and 200k characters.

**Operations:** 100,000 per benchmark run.

**Random seed:** 2026.

### Workloads

- **Local:** 65% insertions, 25% backspaces and 10% small cursor movements around the middle of the document.
- **Scattered:** Random cursor jumps before editing operations.
- **Mixed:** 80% local editing and 20% random cursor jumps.

### Measurement procedure

- One warm-up run.
- Five timed runs.
- Median execution time reported.
- Correctness verified by comparing the final text of all three structures.

## 4. Repository Structure

```text
DSA-Project-250901005-AI-02/
│
├── src/
│   ├── DynamicArrayBuffer.cpp
│   ├── DynamicArrayBuffer.h
│   ├── LinkedListBuffer.cpp
│   ├── LinkedListBuffer.h
│   ├── GapBuffer.cpp
│   ├── GapBuffer.h
│   ├── TextBuffer.h
│   ├── UndoRedo.cpp
│   └── UndoRedo.h
│
├── Benchmarks/
│   ├── Workload.cpp
│   ├── Workload.h
│   ├── benchmark.cpp
│   ├── cli.cpp
│   ├── results.csv
│   └── cli_results.csv
│
├── Tests/
│   ├── test_array.cpp
│   ├── test_gap.cpp
│   ├── test_list.cpp
│   ├── test_undo.cpp
│   └── test_workload.cpp
│
├── Reports/
│   ├── Technical report (PDF)
│   └── Benchmark charts
│
├── .gitignore
└── README.md
```

## 5. Build and Run

**Requirements:** A C++17-compatible compiler. Tested with GCC 16.2.0 using MSYS2 UCRT64.

Run the following commands from the repository root.

### Compile and run the interactive CLI

```bash
g++ -std=c++17 -O2 src/DynamicArrayBuffer.cpp src/LinkedListBuffer.cpp src/GapBuffer.cpp src/UndoRedo.cpp Benchmarks/Workload.cpp Benchmarks/cli.cpp -o cli.exe
./cli.exe
```

The interactive application supports:

- Selecting and switching between buffer structures.
- Loading a document.
- Typing and deleting characters.
- Moving the cursor and displaying text.
- Undo and redo operations.
- Running a stress test across all three structures.
- Exporting CLI stress-test results to CSV.

### Run unit tests

Example: Gap Buffer

```bash
g++ -std=c++17 src/GapBuffer.cpp Tests/test_gap.cpp -o test_gap.exe
./test_gap.exe
```

Undo/redo tests:

```bash
g++ -std=c++17 src/DynamicArrayBuffer.cpp src/LinkedListBuffer.cpp src/GapBuffer.cpp src/UndoRedo.cpp Tests/test_undo.cpp -o test_undo.exe
./test_undo.exe
```

### Run the full benchmark

```bash
g++ -std=c++17 -O2 -static src/DynamicArrayBuffer.cpp src/LinkedListBuffer.cpp src/GapBuffer.cpp Benchmarks/Workload.cpp Benchmarks/benchmark.cpp -o benchmark.exe
./benchmark.exe 5
```

Quick benchmark:

```bash
./benchmark.exe 1 25000
```

The full benchmark writes results to `Benchmarks/results.csv`.

## 6. Benchmark Results

Median execution time in milliseconds for 100,000 operations.

**Test environment:** AMD Ryzen 3 PRO 3300U, 8 GB RAM, Windows 10 Pro, GCC `-O2`.

| Workload | N | Dynamic Array | Linked List | Gap Buffer |
|---|---:|---:|---:|---:|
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

### Peak memory usage

At N = 200,000 characters under the mixed workload:

| Structure | Peak Memory |
|---|---:|
| Dynamic Array | 0.38 MB |
| Gap Buffer | 0.38 MB |
| Doubly Linked List | 5.31 MB |

### Performance observations

- **Gap Buffer:** Fastest in all 15 tested configurations, particularly effective for local editing.
- **Dynamic Array:** Competitive for scattered editing because of compact storage and efficient indexing, but middle insertions and deletions require shifting elements.
- **Doubly Linked List:** Performs well for local cursor-based editing but suffers significantly when frequent random cursor jumps are required. Its node-based storage also increases memory consumption.
- **Workload matters:** The best theoretical operation complexity does not automatically guarantee the best overall performance. Cursor movement and memory overhead also affect real-world results.

## 7. Conclusion

The benchmark results demonstrate that the Gap Buffer provides the strongest overall performance for the tested workloads. Its ability to perform local insertions and deletions efficiently makes it particularly suitable for text editors.

The Dynamic Array offers compact storage and performs better than the Linked List for scattered and mixed editing in these experiments. The Doubly Linked List benefits from local cursor operations but becomes expensive when frequent random jumps are involved.

The project demonstrates the importance of analysing both algorithmic complexity and actual performance through controlled experiments.

## Project Status

- [x] Common TextBuffer interface
- [x] Dynamic Array implementation
- [x] Doubly Linked List implementation
- [x] Gap Buffer implementation
- [x] Undo/redo using two stacks
- [x] Seeded workload generator
- [x] Benchmark harness and results
- [x] Unit tests
- [x] Interactive CLI driver
- [x] Technical report and benchmark charts

## AI and Reference Declaration

An AI assistant (Claude by Anthropic) was used for project guidance, code drafting and debugging. All code was compiled, run and tested by the author, and all results come from the author's own benchmark runs.

**Dataset:** Project Gutenberg #1342, *Pride and Prejudice* (public domain).
