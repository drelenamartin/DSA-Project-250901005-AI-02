#pragma once
class TextBuffer {
public:
    virtual ~TextBuffer() {}
    virtual void insert(char c) = 0;         // insert at cursor
    virtual void remove() = 0;               // delete char before cursor
    virtual void moveCursor(int delta) = 0;  // move left/right
    virtual void jumpTo(int pos) = 0;        // absolute position
    virtual char charAt(int i) const = 0;
    virtual int size() const = 0;
    virtual int cursor() const = 0;
};
