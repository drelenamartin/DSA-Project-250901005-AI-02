#include "DynamicArrayBuffer.h"

DynamicArrayBuffer::DynamicArrayBuffer() {
    capacity = 16;
    data = new char[capacity];
    len = 0;
    cur = 0;
}

DynamicArrayBuffer::~DynamicArrayBuffer() {
    delete[] data;
}

// Double the capacity: allocate new block, copy, free old block.
void DynamicArrayBuffer::grow() {
    int newCapacity = capacity * 2;
    char* newData = new char[newCapacity];
    for (int i = 0; i < len; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

// Insert c at the cursor. Everything from cur onward shifts right: O(n).
void DynamicArrayBuffer::insert(char c) {
    if (len == capacity) {
        grow();
    }
    // Loop from the END backward so we don't overwrite characters.
    for (int i = len; i > cur; i--) {
        data[i] = data[i - 1];
    }
    data[cur] = c;
    len++;
    cur++;
}

// Delete the character before the cursor (backspace). Shifts left: O(n).
void DynamicArrayBuffer::remove() {
    if (cur == 0) {
        return;  // nothing before the cursor
    }
    for (int i = cur; i < len; i++) {
        data[i - 1] = data[i];
    }
    len--;
    cur--;
}

void DynamicArrayBuffer::moveCursor(int delta) {
    cur += delta;
    if (cur < 0) cur = 0;
    if (cur > len) cur = len;
}

void DynamicArrayBuffer::jumpTo(int pos) {
    cur = pos;
    if (cur < 0) cur = 0;
    if (cur > len) cur = len;
}

char DynamicArrayBuffer::charAt(int i) const {
    if (i < 0 || i >= len) {
        return '\0';
    }
    return data[i];
}

int DynamicArrayBuffer::size() const { return len; }
int DynamicArrayBuffer::cursor() const { return cur; }