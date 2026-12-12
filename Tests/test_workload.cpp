#include <iostream>
#include <string>
#include "../Benchmarks/Workload.h"
#include "../src/DynamicArrayBuffer.h"
#include "../src/LinkedListBuffer.h"
#include "../src/GapBuffer.h"

static int failures = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "PASS" : "FAIL") << "  " << name << "\n";
    if (!ok) failures++;
}

std::string toString(const TextBuffer& b) {
    std::string s;
    for (int i = 0; i < b.size(); i++) s += b.charAt(i);
    return s;
}

template <class Buf>
std::string runAll(const std::vector<Op>& ops, int n) {
    Buf b;
    for (int i = 0; i < n; i++) b.insert('a' + i % 26);
    for (const Op& op : ops) applyOp(b, op);
    return toString(b) + "|" + std::to_string(b.cursor());
}

int main() {
    Workload all[] = {Workload::Local, Workload::Scattered, Workload::Mixed};
    for (Workload w : all) {
        std::string name = workloadName(w);
        std::vector<Op> o1 = generateOps(w, 2000, 5000, 42);
        std::vector<Op> o2 = generateOps(w, 2000, 5000, 42);

        bool same = (o1.size() == 5000 && o1.size() == o2.size());
        for (size_t i = 0; same && i < o1.size(); i++) {
            if (o1[i].type != o2[i].type || o1[i].arg != o2[i].arg) same = false;
        }
        check(same, name + ": same seed gives the same 5000 ops");

        std::string a = runAll<DynamicArrayBuffer>(o1, 2000);
        std::string l = runAll<LinkedListBuffer>(o1, 2000);
        std::string g = runAll<GapBuffer>(o1, 2000);
        check(a == l && a == g, name + ": array, list and gap end with identical text");
    }
    std::cout << (failures == 0 ? "\nALL TESTS PASSED\n" : "\nSOME TESTS FAILED\n");
    return failures;
}