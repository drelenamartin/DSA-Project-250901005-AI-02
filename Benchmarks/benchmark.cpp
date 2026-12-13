#include <iostream>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <vector>
#include <string>
#include <cstdlib>
#include <new>
#include "Workload.h"
#include "../src/DynamicArrayBuffer.h"
#include "../src/LinkedListBuffer.h"
#include "../src/GapBuffer.h"

// ---------- Heap tracking: counts bytes requested through new/delete ----------
static size_t g_cur = 0;    // bytes currently allocated
static size_t g_peak = 0;   // highest g_cur since last reset

void* operator new(size_t n) {
    void* p = std::malloc(n + 16);
    if (!p) throw std::bad_alloc();
    *static_cast<size_t*>(p) = n;          // remember the size in a 16-byte header
    g_cur += n;
    if (g_cur > g_peak) g_peak = g_cur;
    return static_cast<char*>(p) + 16;
}

void operator delete(void* p) noexcept {
    if (!p) return;
    char* base = static_cast<char*>(p) - 16;
    g_cur -= *reinterpret_cast<size_t*>(base);
    std::free(base);
}

void operator delete(void* p, size_t) noexcept { operator delete(p); }

// ---------- Benchmark code ----------
using Clock = std::chrono::steady_clock;

struct Result {
    double ms;
    double peakBytes;
    unsigned long long checksum;
};

// Hash of size, cursor and up to ~2000 evenly spaced characters.
// (Sampling keeps the list's O(n) charAt from making this check too slow.)
unsigned long long checksum(const TextBuffer& b) {
    unsigned long long h = 1469598103934665603ULL;
    int sz = b.size();
    int stride = sz / 2000;
    if (stride < 1) stride = 1;
    for (int i = 0; i < sz; i += stride) {
        h ^= static_cast<unsigned char>(b.charAt(i));
        h *= 1099511628211ULL;
    }
    h ^= static_cast<unsigned long long>(sz);
    h *= 1099511628211ULL;
    h ^= static_cast<unsigned long long>(b.cursor());
    h *= 1099511628211ULL;
    return h;
}

template <class Buf>
Result runOnce(const std::string& book, int n, const std::vector<Op>& ops) {
    size_t base = g_cur;
    g_peak = g_cur;

    Buf b;
    for (int i = 0; i < n; i++) b.insert(book[i % book.size()]);   // setup, not timed

    auto t0 = Clock::now();
    for (const Op& op : ops) applyOp(b, op);                       // timed section
    auto t1 = Clock::now();

    Result r;
    r.ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    r.peakBytes = static_cast<double>(g_peak - base);
    r.checksum = checksum(b);
    return r;
}

template <class Buf>
Result benchStructure(const std::string& book, int n, const std::vector<Op>& ops, int runs) {
    runOnce<Buf>(book, n, ops);                    // warm-up, discarded
    std::vector<double> times;
    Result last = {0, 0, 0};
    for (int i = 0; i < runs; i++) {
        last = runOnce<Buf>(book, n, ops);
        times.push_back(last.ms);
    }
    std::sort(times.begin(), times.end());
    last.ms = times[times.size() / 2];             // median
    return last;
}

int main(int argc, char** argv) {
    int runs = (argc > 1) ? std::atoi(argv[1]) : 5;
    int maxN = (argc > 2) ? std::atoi(argv[2]) : 200000;
    if (runs < 1) runs = 1;

    std::string book = loadBook("data/book.txt");
    if (book.empty()) {
        std::cout << "WARNING: data/book.txt not found, using synthetic text.\n";
        for (int i = 0; i < 300000; i++) book += (i % 7 == 6) ? ' ' : static_cast<char>('a' + (i * 7) % 26);
    }

    const int OPS = 100000;
    const unsigned SEED = 2026;
    int sizes[] = {10000, 25000, 50000, 100000, 200000};
    Workload workloads[] = {Workload::Local, Workload::Scattered, Workload::Mixed};

    std::ofstream csv("Benchmarks/results.csv");
    if (!csv) {
        std::cout << "Cannot write Benchmarks/results.csv (run from the repo root).\n";
        return 1;
    }
    csv << "structure,workload,n,ops,median_ms,ops_per_sec,peak_mb,bytes_per_char,checksum_match\n";

    bool allMatch = true;
    for (Workload w : workloads) {
        for (int n : sizes) {
            if (n > maxN) continue;
            std::vector<Op> ops = generateOps(w, n, OPS, SEED);

            Result a = benchStructure<DynamicArrayBuffer>(book, n, ops, runs);
            Result l = benchStructure<LinkedListBuffer>(book, n, ops, runs);
            Result g = benchStructure<GapBuffer>(book, n, ops, runs);

            bool ok = (a.checksum == l.checksum && a.checksum == g.checksum);
            if (!ok) allMatch = false;

            auto row = [&](const char* name, const Result& r) {
                double opsPerSec = OPS / (r.ms / 1000.0);
                double mb = r.peakBytes / (1024.0 * 1024.0);
                csv << name << "," << workloadName(w) << "," << n << "," << OPS << ","
                    << r.ms << "," << opsPerSec << "," << mb << ","
                    << r.peakBytes / n << "," << (ok ? 1 : 0) << "\n";
            };
            row("array", a);
            row("list", l);
            row("gap", g);
            csv.flush();

            std::cout << workloadName(w) << " n=" << n
                      << "  array=" << a.ms << " ms"
                      << "  list=" << l.ms << " ms"
                      << "  gap=" << g.ms << " ms"
                      << (ok ? "" : "   MISMATCH") << std::endl;
        }
    }
    std::cout << (allMatch ? "\nAll structures produced identical results.\n"
                           : "\nWARNING: structures disagree, check for a bug.\n");
    return allMatch ? 0 : 1;
}