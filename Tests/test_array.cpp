#include <iostream>
#include <string>
#include <cstdlib>
#include "../src/DynamicArrayBuffer.h"

static int failures = 0;

void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS" : "FAIL") << "  " << name << "\n";
    if (!ok) failures++;
}

std::string toString(const TextBuffer& b) {
    std::string s;
    for (int i = 0; i < b.size(); i++) s += b.charAt(i);
    return s;
}

int main() {
    // 1. Basic insert
    DynamicArrayBuffer b;
    for (char c : std::string("HELLO")) b.insert(c);
    check(toString(b) == "HELLO" && b.size() == 5, "insert HELLO");

    // 2. Insert in the middle
    b.jumpTo(2);
    b.insert('X');
    check(toString(b) == "HEXLLO", "middle insert");

    // 3. Remove (backspace)
    b.remove();
    check(toString(b) == "HELLO", "remove");

    // 4. Insert at position 0
    b.jumpTo(0);
    b.insert('>');
    check(toString(b) == ">HELLO", "insert at start");

    // 5. Remove at position 0 does nothing
    b.jumpTo(0);
    b.remove();
    check(toString(b) == ">HELLO", "remove at start is a no-op");

    // 6. Empty buffer edge cases
    DynamicArrayBuffer e;
    e.remove();
    e.jumpTo(-5);
    check(e.cursor() == 0, "jump below 0 clamps to 0");
    e.jumpTo(999);
    check(e.cursor() == 0 && e.size() == 0, "jump past end clamps to size");
    check(e.charAt(0) == '\0', "charAt on empty returns null char");

    // 7. moveCursor clamping
    DynamicArrayBuffer m;
    for (char c : std::string("abc")) m.insert(c);
    m.moveCursor(-100);
    check(m.cursor() == 0, "moveCursor clamps at 0");
    m.moveCursor(100);
    check(m.cursor() == 3, "moveCursor clamps at size");

    // 8. Growth: 1000 inserts forces several grow() calls
    DynamicArrayBuffer g;
    for (int i = 0; i < 1000; i++) g.insert('a');
    check(g.size() == 1000, "growth to 1000 chars");

    // 9. Randomized comparison against std::string
    DynamicArrayBuffer r;
    std::string ref;
    int refCur = 0;
    srand(12345);
    bool same = true;
    for (int i = 0; i < 20000 && same; i++) {
        int op = rand() % 4;
        if (op == 0 || op == 1) {                       // insert
            char c = 'a' + rand() % 26;
            r.insert(c);
            ref.insert(ref.begin() + refCur, c);
            refCur++;
        } else if (op == 2) {                           // remove
            r.remove();
            if (refCur > 0) { ref.erase(refCur - 1, 1); refCur--; }
        } else {                                        // jump
            int pos = rand() % (ref.size() + 1);
            r.jumpTo(pos);
            refCur = pos;
        }
        if (toString(r) != ref || r.cursor() != refCur) same = false;
    }
    check(same, "20000 random ops match std::string");

    std::cout << (failures == 0 ? "\nALL TESTS PASSED\n" : "\nSOME TESTS FAILED\n");
    return failures;
}