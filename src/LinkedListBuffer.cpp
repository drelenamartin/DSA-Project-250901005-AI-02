#include "LinkedListBuffer.h"

LinkedListBuffer::LinkedListBuffer() {
    head = new Node();
    tail = new Node();
    head->next = tail;
    tail->prev = head;
    curNode = tail;   // empty list: the cursor sits at the tail sentinel
    len = 0;
    cur = 0;
}

// Free every node, including both sentinels.
LinkedListBuffer::~LinkedListBuffer() {
    Node* n = head;
    while (n != nullptr) {
        Node* next = n->next;
        delete n;
        n = next;
    }
}
// Starts from the nearest of head, tail, or cursor to minimize pointer hops
// Return the node at index i (i == len returns the tail sentinel).
LinkedListBuffer::Node* LinkedListBuffer::nodeAt(int i) const {
    int fromHead = i;
    int fromTail = len - i;
    int fromCur  = (i > cur) ? (i - cur) : (cur - i);

    // Closest to the cursor: walk from curNode
    if (fromCur <= fromHead && fromCur <= fromTail) {
        Node* n = curNode;
        if (i > cur) {
            for (int k = 0; k < fromCur; k++) n = n->next;
        } else {
            for (int k = 0; k < fromCur; k++) n = n->prev;
        }
        return n;
    }

    // Closest to the head: walk forward from index 0
    if (fromHead <= fromTail) {
        Node* n = head->next;
        for (int k = 0; k < fromHead; k++) n = n->next;
        return n;
    }

    // Closest to the tail: walk backward from index len
    Node* n = tail;
    for (int k = 0; k < fromTail; k++) n = n->prev;
    return n;
}

// Insert c just before the cursor node: O(1), no shifting.
void LinkedListBuffer::insert(char c) {
    Node* n = new Node(c);
    n->prev = curNode->prev;
    n->next = curNode;
    curNode->prev->next = n;
    curNode->prev = n;
    len++;
    cur++;   // curNode stays the same: it is still the node after the cursor
}

// Backspace: unlink the node before the cursor: O(1).
void LinkedListBuffer::remove() {
    if (cur == 0) {
        return;   // nothing before the cursor
    }
    Node* victim = curNode->prev;
    victim->prev->next = curNode;
    curNode->prev = victim->prev;
    delete victim;
        len--;
    cur--;
}

void LinkedListBuffer::jumpTo(int pos) {
    if (pos < 0) pos = 0;
    if (pos > len) pos = len;
    curNode = nodeAt(pos);
    cur = pos;
}

void LinkedListBuffer::moveCursor(int delta) {
    jumpTo(cur + delta);
}

char LinkedListBuffer::charAt(int i) const {
    if (i < 0 || i >= len) {
        return '\0';
    }
    return nodeAt(i)->data;
}

int LinkedListBuffer::size() const { return len; }
int LinkedListBuffer::cursor() const { return cur; }