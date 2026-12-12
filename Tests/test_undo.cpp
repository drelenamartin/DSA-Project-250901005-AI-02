#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "../src/DynamicArrayBuffer.h"
#include "../src/LinkedListBuffer.h"
#include "../src/GapBuffer.h"
#include "../src/UndoRedo.h"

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
void runSuite(const std::string& label) {
    // 1. Undo and redo inserts
    {
        Buf b;
        UndoRedoEditor ed(b);
        for (char c : std::string("abc")) ed.insert(c);
        check(ed.undo() && toString(b) == "ab", label + ": undo insert");
        check(ed.undo() && toString(b) == "a", label + ": undo twice");
        check(ed.redo() && toString(b) == "ab", label + ": redo insert");
    }
    // 2. Undo a delete restores the character
    {
        Buf b;
        UndoRedoEditor ed(b);
        for (char c : std::string("hello")) ed.insert(c);
        b.jumpTo(3);
        ed.remove();                                   // removes the first 'l'
        check(toString(b) == "helo", label + ": remove");
        check(ed.undo() && toString(b) == "hello", label + ": undo delete");
        check(ed.redo() && toString(b) == "helo", label + ": redo delete");
    }
    // 3. A new edit clears redo history
    {
        Buf b;
        UndoRedoEditor ed(b);
        ed.insert('a');
        ed.insert('b');
        ed.undo();
        check(ed.canRedo(), label + ": canRedo after undo");
        ed.insert('z');
        check(!ed.canRedo() && !ed.redo(), label + ": new edit clears redo");
    }
    // 4. Empty stacks
    {
        Buf b;
        UndoRedoEditor ed(b);
        check(!ed.undo() && !ed.redo() && !ed.canUndo(), label + ": empty undo/redo return false");
        ed.remove();                                   // no-op, must not be recorded
        check(!ed.canUndo(), label + ": remove on empty records nothing");
    }
    // 5. Randomized test against std::string snapshots
    {
        Buf b;
        UndoRedoEditor ed(b);
        std::string ref;
        int refCur = 0;
        std::vector<std::string> undoSnap, redoSnap;
        srand(777);
        bool same = true;
        for (int i = 0; i < 5000 && same; i++) {
            int op = rand() % 6;
            if (op == 0 || op == 1) {                  // insert
                char c = 'a' + rand() % 26;
                undoSnap.push_back(ref);
                redoSnap.clear();
                ed.insert(c);
                ref.insert(ref.begin() + refCur, c);
                refCur++;
            } else if (op == 2) {                      // remove
                if (refCur > 0) {
                    undoSnap.push_back(ref);
                    redoSnap.clear();
                    ref.erase(refCur - 1, 1);
                    refCur--;
                }
                ed.remove();
            } else if (op == 3) {                      // jump
                int pos = rand() % (ref.size() + 1);
                b.jumpTo(pos);
                refCur = pos;
            } else if (op == 4) {                      // undo
                bool ok = ed.undo();
                if (!undoSnap.empty()) {
                    redoSnap.push_back(ref);
                    ref = undoSnap.back();
                    undoSnap.pop_back();
                    if (!ok) same = false;
                } else if (ok) {
                    same = false;
                }
                refCur = b.cursor();                   // cursor after undo is not compared
            } else {                                   // redo
                bool ok = ed.redo();
                if (!redoSnap.empty()) {
                    undoSnap.push_back(ref);
                    ref = redoSnap.back();
                    redoSnap.pop_back();
                    if (!ok) same = false;
                } else if (ok) {
                    same = false;
                }
                refCur = b.cursor();
            }
            if (toString(b) != ref) same = false;
            if (b.cursor() < 0 || b.cursor() > b.size()) same = false;
            if (op <= 3 && b.cursor() != refCur) same = false;
        }
        check(same, label + ": 5000 random ops with undo/redo match reference");
    }
}

int main() {
    runSuite<DynamicArrayBuffer>("array");
    runSuite<LinkedListBuffer>("list");
    runSuite<GapBuffer>("gap");
    std::cout << (failures == 0 ? "\nALL TESTS PASSED\n" : "\nSOME TESTS FAILED\n");
    return failures;
}