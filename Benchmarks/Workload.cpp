#include "Workload.h"
#include <random>
#include <fstream>
#include <sstream>

const char* workloadName(Workload w) {
    switch (w) {
        case Workload::Local:     return "local";
        case Workload::Scattered: return "scattered";
        default:                  return "mixed";
    }
}

std::vector<Op> generateOps(Workload w, int n, int count, unsigned seed) {
    std::mt19937 rng(seed);
    auto rnd = [&](int lo, int hi) {
        return std::uniform_int_distribution<int>(lo, hi)(rng);
    };

    // The generator mirrors the document size and cursor so that every
    // jump position it produces is valid.
    int size = n;
    int cur = n;                 // the document is built by typing, so the cursor starts at the end
    std::vector<Op> ops;
    ops.reserve(count);

    auto emit = [&](char type, int arg) {
        ops.push_back({type, arg});
        if (type == 'I') {
            size++; cur++;
        } else if (type == 'D') {
            if (cur > 0) { size--; cur--; }
        } else if (type == 'J') {
            cur = arg < 0 ? 0 : (arg > size ? size : arg);
        } else {
            int c = cur + arg;
            cur = c < 0 ? 0 : (c > size ? size : c);
        }
    };

    // Typing near the cursor: 65% insert, 25% backspace, 10% small cursor move.
    auto localEdit = [&]() {
        int r = rnd(0, 99);
        if (r < 65)      emit('I', 'a' + rnd(0, 25));
        else if (r < 90) emit('D', 0);
        else             emit('M', rnd(-5, 5));
    };

    if (w == Workload::Scattered) {
        // Every edit is preceded by a jump to a random position.
        while ((int)ops.size() < count) {
            emit('J', rnd(0, size));
            if ((int)ops.size() < count) {
                if (rnd(0, 99) < 70) emit('I', 'a' + rnd(0, 25));
                else                 emit('D', 0);
            }
        }
    } else {
        emit('J', n / 2);        // start typing in the middle of the document
        while ((int)ops.size() < count) {
            if (w == Workload::Mixed && rnd(0, 99) < 20) {
                emit('J', rnd(0, size));     // 20% random jumps
            } else {
                localEdit();                 // 80% local edits
            }
        }
    }
    return ops;
}

std::string loadBook(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return "";
    std::stringstream ss;
    ss << f.rdbuf();
    std::string s = ss.str();
    for (char& c : s) {
        if (c == '\n' || c == '\r' || c == '\t') c = ' ';   // keep it single-line text
    }
    return s;
}