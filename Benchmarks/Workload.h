#pragma once
#include <string>
#include <vector>
#include "../src/TextBuffer.h"

// One recorded edit operation.
//  'I' insert character (arg = char code)
//  'D' delete (backspace)
//  'J' jump to absolute position (arg = position)
//  'M' move cursor by arg
struct Op {
    char type;
    int arg;
};

enum class Workload { Local, Scattered, Mixed };

const char* workloadName(Workload w);

// Same (workload, n, count, seed) always gives the same sequence,
// so all three structures receive identical edits.
std::vector<Op> generateOps(Workload w, int n, int count, unsigned seed);

// Reads a whole text file into a string (empty string if missing).
std::string loadBook(const std::string& path);

inline void applyOp(TextBuffer& b, const Op& op) {
    switch (op.type) {
        case 'I': b.insert(static_cast<char>(op.arg)); break;
        case 'D': b.remove(); break;
        case 'J': b.jumpTo(op.arg); break;
        case 'M': b.moveCursor(op.arg); break;
    }
}