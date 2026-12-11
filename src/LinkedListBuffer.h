#pragma once
#include "TextBuffer.h"
class LinkedListBuffer : public TextBuffer {
private:
    struct Node {
        char data;
        Node* prev;
        Node* next;
        Node(char c = '\0') : data(c), prev(nullptr), next(nullptr) {}
    };

    Node* head;     // sentinel before the first character
    Node* tail;     // sentinel after the last character
    Node* curNode;  // node AT the cursor index (tail if cursor is at the end)
    int len;        // number of real characters
    int cur;        // cursor index (0..len)

    Node* nodeAt(int i) const;  // walk from the nearest of head, tail, cursor

public:
    LinkedListBuffer();
    ~LinkedListBuffer();

    // Owns raw nodes, so copying is forbidden (prevents double-free)
    LinkedListBuffer(const LinkedListBuffer&) = delete;
    LinkedListBuffer& operator=(const LinkedListBuffer&) = delete;

    void insert(char c) override;
    void remove() override;
    void moveCursor(int delta) override;
    void jumpTo(int pos) override;
    char charAt(int i) const override;
    int size() const override;
    int cursor() const override;
};