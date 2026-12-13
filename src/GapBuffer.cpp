#include "GapBuffer.h"
#include<cstring>


GapBuffer::GapBuffer() {
    capacity = 16;               // initial gap size
    buf = new char[capacity];
    gapStart = 0;
    gapEnd = capacity;           // the whole array is gap
}

GapBuffer::~GapBuffer() {
    delete[] buf;
}

// Double the capacity. Text before the gap stays put; text after the gap
// moves to the end of the new array, so the gap grows by 'extra' slots.
void GapBuffer::grow() {
    int newCapacity = capacity * 2;
    int extra = newCapacity - capacity;
    char* newBuf = new char[newCapacity];

    for (int i = 0; i < gapStart; i++) {
        newBuf[i] = buf[i];                  // left part
    }
    for (int i = gapEnd; i < capacity; i++) {
        newBuf[i + extra] = buf[i];          // right part, shifted
    }

    delete[] buf;
    buf = newBuf;
    gapEnd += extra;
    capacity = newCapacity;
}

// Slide the gap so that it starts at index pos (0..size()).
// Cost is O(distance moved): one copy per character crossed.
// Slide the gap so that it starts at index pos (0..size()).
// Cost is O(distance moved): one byte copied per character crossed.
void GapBuffer::moveGap(int pos) {
    if (pos < gapStart) {              // move gap LEFT by n slots
        int n = gapStart - pos;
        std::memmove(buf + gapEnd - n, buf + pos, n);
        gapStart -= n;
        gapEnd -= n;
    } else if (pos > gapStart) {       // move gap RIGHT by n slots
        int n = pos - gapStart;
        std::memmove(buf + gapStart, buf + gapEnd, n);
        gapStart += n;
        gapEnd += n;
    }
}

// Write into the gap: O(1) amortized (grow only when the gap is full).
void GapBuffer::insert(char c) {
    if (gapStart == gapEnd) {
        grow();
    }
    buf[gapStart] = c;
    gapStart++;
}

// Backspace: widen the gap by one slot: O(1).
void GapBuffer::remove() {
    if (gapStart == 0) {
        return;   // nothing before the cursor
    }
    gapStart--;
}

void GapBuffer::jumpTo(int pos) {
    if (pos < 0) pos = 0;
    if (pos > size()) pos = size();
    moveGap(pos);
}

void GapBuffer::moveCursor(int delta) {
    jumpTo(gapStart + delta);
}

// Index i is before the gap: direct. After the gap: skip over the gap.
char GapBuffer::charAt(int i) const {
    if (i < 0 || i >= size()) {
        return '\0';
    }
    if (i < gapStart) {
        return buf[i];
    }
    return buf[i + (gapEnd - gapStart)];
}

int GapBuffer::size() const { return capacity - (gapEnd - gapStart); }
int GapBuffer::cursor() const { return gapStart; }