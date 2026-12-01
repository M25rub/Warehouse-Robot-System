#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include "Utils.h"

// =====================================================================
//  MODULE 8: Operation history stack for undo
// =====================================================================

const int UNDO_QUANTITY = 1;
const int UNDO_BLOCK = 2;
const int UNDO_MAINTENANCE = 3;
struct UndoEntry {
    int type;
    string productId;
    string rackId;
    int oldQuantity;
    int newQuantity;
    string fromId;
    string toId;
    bool oldBlocked;
    string robotId;
    string oldStatus;
    string newStatus;
    UndoEntry* next; };

class UndoStack {
public:
    UndoEntry* top;
    int size;
    UndoStack();
    ~UndoStack();
    UndoEntry* makeEntry(int type);
    void push(UndoEntry* entry);
    void pop();
    bool isEmpty();
    void describe(UndoEntry* entry);
    void displayAll(); };

#endif
