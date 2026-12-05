#pragma once
#include "TextBuffer.h"

class DynamicArrayBuffer : public TextBuffer {
private:
    char* data;     // character storage
    int len;        // characters stored
    int capacity;   // allocated size
    int cur;        // cursor position (0..len)

    void grow();    // double the capacity

public:
    DynamicArrayBuffer();
    ~DynamicArrayBuffer();

    // Owns raw memory, so copying is forbidden (prevents double-free)
    DynamicArrayBuffer(const DynamicArrayBuffer&) = delete;
    DynamicArrayBuffer& operator=(const DynamicArrayBuffer&) = delete;

    void insert(char c) override;
    void remove() override;
    void moveCursor(int delta) override;
    void jumpTo(int pos) override;
    char charAt(int i) const override;
    int size() const override;
    int cursor() const override;
};