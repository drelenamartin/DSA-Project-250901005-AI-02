#include "UndoRedo.h"

// ---------- OpStack ----------

OpStack::OpStack() {
    capacity = 16;
    data = new EditOp[capacity];
    count = 0;
}

OpStack::~OpStack() {
    delete[] data;
}

void OpStack::grow() {
    int newCapacity = capacity * 2;
    EditOp* newData = new EditOp[newCapacity];
    for (int i = 0; i < count; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void OpStack::push(const EditOp& op) {
    if (count == capacity) {
        grow();
    }
    data[count] = op;
    count++;
}

bool OpStack::pop(EditOp& out) {
    if (count == 0) {
        return false;
    }
    count--;
    out = data[count];
    return true;
}

bool OpStack::empty() const { return count == 0; }
int OpStack::size() const { return count; }
void OpStack::clear() { count = 0; }

// ---------- UndoRedoEditor ----------

UndoRedoEditor::UndoRedoEditor(TextBuffer& b) : buf(b) {}

void UndoRedoEditor::insert(char c) {
    EditOp op = { 'I', buf.cursor(), c };   // char will sit at the old cursor index
    buf.insert(c);
    undoStack.push(op);
    redoStack.clear();                      // a new edit invalidates redo history
}

void UndoRedoEditor::remove() {
    if (buf.cursor() == 0) {
        return;                             // nothing deleted, nothing to record
    }
    int pos = buf.cursor() - 1;             // index of the char being deleted
    char ch = buf.charAt(pos);              // remember it so undo can restore it
    buf.remove();
    EditOp op = { 'D', pos, ch };
    undoStack.push(op);
    redoStack.clear();
}

bool UndoRedoEditor::undo() {
    EditOp op;
    if (!undoStack.pop(op)) {
        return false;
    }
    if (op.type == 'I') {
        buf.jumpTo(op.pos + 1);             // just after the inserted char
        buf.remove();                       // delete it
    } else {
        buf.jumpTo(op.pos);
        buf.insert(op.ch);                  // put the deleted char back
    }
    redoStack.push(op);
    return true;
}

bool UndoRedoEditor::redo() {
    EditOp op;
    if (!redoStack.pop(op)) {
        return false;
    }
    if (op.type == 'I') {
        buf.jumpTo(op.pos);
        buf.insert(op.ch);                  // insert it again
    } else {
        buf.jumpTo(op.pos + 1);
        buf.remove();                       // delete it again
    }
    undoStack.push(op);
    return true;
}

bool UndoRedoEditor::canUndo() const { return !undoStack.empty(); }
bool UndoRedoEditor::canRedo() const { return !redoStack.empty(); }
TextBuffer& UndoRedoEditor::buffer() { return buf; }