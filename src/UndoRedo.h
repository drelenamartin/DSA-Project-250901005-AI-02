#pragma once
#include "TextBuffer.h"

// One recorded edit.
// type 'I' = inserted ch at index pos
// type 'D' = deleted ch that was at index pos
struct EditOp {
    char type;
    int pos;
    char ch;
};

// Stack of edits, written from scratch (growable array).
class OpStack {
private:
    EditOp* data;
    int count;
    int capacity;
    void grow();

public:
    OpStack();
    ~OpStack();
    OpStack(const OpStack&) = delete;
    OpStack& operator=(const OpStack&) = delete;

    void push(const EditOp& op);
    bool pop(EditOp& out);   // false if empty
    bool empty() const;
    int size() const;
    void clear();
};

// Wraps any TextBuffer and adds undo/redo.
class UndoRedoEditor {
private:
    TextBuffer& buf;
    OpStack undoStack;
    OpStack redoStack;

public:
    explicit UndoRedoEditor(TextBuffer& b);

    void insert(char c);     // insert at cursor and record it
    void remove();           // backspace and record it
    bool undo();             // false if nothing to undo
    bool redo();             // false if nothing to redo
    bool canUndo() const;
    bool canRedo() const;
    TextBuffer& buffer();
};