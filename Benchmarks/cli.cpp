#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <memory>
#include "Workload.h"
#include "../src/DynamicArrayBuffer.h"
#include "../src/LinkedListBuffer.h"
#include "../src/GapBuffer.h"
#include "../src/UndoRedo.h"

using Clock = std::chrono::steady_clock;
static std::string g_book;

static void loadBookOnce() {
    if (!g_book.empty()) return;
    g_book = loadBook("data/book.txt");
    if (g_book.empty()) {
        std::cout << "(data/book.txt not found, using synthetic text)\n";
        for (int i = 0; i < 300000; i++)
            g_book += (i % 7 == 6) ? ' ' : static_cast<char>('a' + (i * 7) % 26);
    }
}

static void fill(TextBuffer& b, int n) {
    for (int i = 0; i < n; i++) b.insert(g_book[i % g_book.size()]);
}

struct Session {
    int kind = 3;
    std::unique_ptr<TextBuffer> buf;
    std::unique_ptr<UndoRedoEditor> ed;
    void reset(int k) {
        ed.reset();
        kind = k;
        if (k == 1)      buf.reset(new DynamicArrayBuffer());
        else if (k == 2) buf.reset(new LinkedListBuffer());
        else             buf.reset(new GapBuffer());
        ed.reset(new UndoRedoEditor(*buf));
    }
    const char* name() const {
        return kind == 1 ? "Dynamic Array" : kind == 2 ? "Linked List" : "Gap Buffer";
    }
};

static int readInt(const std::string& prompt, int def) {
    std::cout << prompt << " [" << def << "]: ";
    std::string s;
    std::getline(std::cin, s);
    if (s.empty()) return def;
    try { return std::stoi(s); } catch (...) { return def; }
}

static void show(TextBuffer& b) {
    int c = b.cursor(), s = b.size();
    int from = c > 40 ? c - 40 : 0;
    int to = (c + 40 < s) ? c + 40 : s;
    std::string left, right;
    for (int i = from; i < c; i++) left += b.charAt(i);
    for (int i = c; i < to; i++) right += b.charAt(i);
    std::cout << "size=" << s << "  cursor=" << c << "\n..." << left << "|" << right << "...\n";
}

static unsigned long long checksum(const TextBuffer& b) {
    unsigned long long h = 1469598103934665603ULL;
    int sz = b.size(), stride = sz / 500;
    if (stride < 1) stride = 1;
    for (int i = 0; i < sz; i += stride) {
        h ^= static_cast<unsigned char>(b.charAt(i));
        h *= 1099511628211ULL;
    }
    h ^= static_cast<unsigned long long>(sz);  h *= 1099511628211ULL;
    h ^= static_cast<unsigned long long>(b.cursor()); h *= 1099511628211ULL;
    return h;
}

template <class B>
double stressOne(int n, const std::vector<Op>& ops, unsigned long long& sum) {
    B b;
    fill(b, n);
    auto t0 = Clock::now();
    for (const Op& op : ops) applyOp(b, op);
    auto t1 = Clock::now();
    sum = checksum(b);
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

static void stressTest() {
    int w = readInt("Workload (1=local, 2=scattered, 3=mixed)", 3);
    int n = readInt("Document size N (characters)", 25000);
    int count = readInt("Number of operations (minimum 10000)", 10000);
    if (count < 10000) count = 10000;
    if (n < 1000) n = 1000;
    Workload wk = (w == 1) ? Workload::Local : (w == 2) ? Workload::Scattered : Workload::Mixed;

    std::vector<Op> ops = generateOps(wk, n, count, 2026);
    unsigned long long sa, sl, sg;
    double ta = stressOne<DynamicArrayBuffer>(n, ops, sa);
    double tl = stressOne<LinkedListBuffer>(n, ops, sl);
    double tg = stressOne<GapBuffer>(n, ops, sg);

    std::cout << "\n" << workloadName(wk) << ", N=" << n << ", ops=" << count << "\n"
              << "  Dynamic Array : " << ta << " ms\n"
              << "  Linked List   : " << tl << " ms\n"
              << "  Gap Buffer    : " << tg << " ms\n"
              << ((sa == sl && sa == sg) ? "  Results identical across structures.\n"
                                         : "  WARNING: results differ!\n");

    const char* path = "Benchmarks/cli_results.csv";
    bool fresh = !std::ifstream(path).good();
    std::ofstream csv(path, std::ios::app);
    if (csv) {
        if (fresh) csv << "structure,workload,n,ops,time_ms\n";
        csv << "array," << workloadName(wk) << "," << n << "," << count << "," << ta << "\n";
        csv << "list,"  << workloadName(wk) << "," << n << "," << count << "," << tl << "\n";
        csv << "gap,"   << workloadName(wk) << "," << n << "," << count << "," << tg << "\n";
        std::cout << "  Appended to " << path << "\n";
    }
}

int main() {
    loadBookOnce();
    Session s;
    s.reset(3);
    fill(*s.buf, 1000);
    s.buf->jumpTo(0);

    while (true) {
        std::cout << "\n=== Text Buffer Engine  [" << s.name() << "] ===\n"
                  << "1 Choose structure       2 Load N book characters\n"
                  << "3 Type text at cursor    4 Backspace k characters\n"
                  << "5 Jump to position       6 Move cursor by k\n"
                  << "7 Show text near cursor  8 Undo     9 Redo\n"
                  << "10 Stress test (all 3 structures, CSV export)\n"
                  << "0 Quit\n> ";
        std::string line;
        if (!std::getline(std::cin, line)) break;
        int c = 0;
        try { c = std::stoi(line); } catch (...) { continue; }

        if (c == 0) break;
        else if (c == 1) {
            int k = readInt("1=Array 2=Linked List 3=Gap Buffer", 3);
            if (k < 1 || k > 3) k = 3;
            s.reset(k);
            std::cout << "Switched to " << s.name() << " (empty document)\n";
        } else if (c == 2) {
            int n = readInt("Characters to load", 10000);
            s.reset(s.kind);
            fill(*s.buf, n);
            s.buf->jumpTo(0);
            show(*s.buf);
        } else if (c == 3) {
            std::cout << "Text: ";
            std::string t;
            std::getline(std::cin, t);
            for (char ch : t) s.ed->insert(ch);
            show(*s.buf);
        } else if (c == 4) {
            int k = readInt("How many", 1);
            for (int i = 0; i < k; i++) s.ed->remove();
            show(*s.buf);
        } else if (c == 5) {
            s.buf->jumpTo(readInt("Position", 0));
            show(*s.buf);
        } else if (c == 6) {
            s.buf->moveCursor(readInt("Delta (negative = left)", 1));
            show(*s.buf);
        } else if (c == 7) {
            show(*s.buf);
        } else if (c == 8) {
            std::cout << (s.ed->undo() ? "Undone\n" : "Nothing to undo\n");
            show(*s.buf);
        } else if (c == 9) {
            std::cout << (s.ed->redo() ? "Redone\n" : "Nothing to redo\n");
            show(*s.buf);
        } else if (c == 10) {
            stressTest();
        }
    }
    return 0;
}