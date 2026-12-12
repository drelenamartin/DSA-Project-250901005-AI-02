#pragma once
#include "TextBuffer.h"

class GapBuffer : public TextBuffer {
private:
    char* buf;       // storage: text, then gap, then text
    int gapStart;    // first empty slot (this is also the cursor index)
    int gapEnd;      // first slot after the gap
    int capacity;    // total allocated size

    void grow();             // double capacity, keep the gap
    void moveGap(int pos);   // slide the gap so gapStart == pos

public:
    GapBuffer();
    ~GapBuffer();

    // Owns raw memory, so copying is forbidden (prevents double-free)
    GapBuffer(const GapBuffer&) = delete;
    GapBuffer& operator=(const GapBuffer&) = delete;

    void insert(char c) override;
    void remove() override;
    void moveCursor(int delta) override;
    void jumpTo(int pos) override;
    char charAt(int i) const override;
    int size() const override;
    int cursor() const override;
};