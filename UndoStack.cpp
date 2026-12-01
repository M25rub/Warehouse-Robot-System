#include "UndoStack.h"

UndoStack::UndoStack() {
    top = NULL;
    size = 0; }

UndoStack::~UndoStack() {
    while (top != NULL) {
        pop(); } }

UndoEntry* UndoStack::makeEntry(int type) {
    UndoEntry* entry = new UndoEntry;
    entry->type = type;
    entry->oldQuantity = 0;
    entry->newQuantity = 0;
    entry->oldBlocked = false;
    entry->next = NULL;
    return entry; }

void UndoStack::push(UndoEntry* entry) {
    entry->next = top;
    top = entry;
    size++; }

void UndoStack::pop() {
    if (top == NULL) {
        return; }
    UndoEntry* old = top;
    top = top->next;
    delete old;
    size--; }

bool UndoStack::isEmpty() {
    return top == NULL; }

void UndoStack::describe(UndoEntry* entry) {
    if (entry->type == UNDO_QUANTITY) {
        cout << "Manual quantity update: " << entry->productId << " in " << entry->rackId << " changed from " << entry->oldQuantity << " to " << entry->newQuantity << endl; }
    else if (entry->type == UNDO_BLOCK) {
        cout << "Pathway blocked: " << entry->fromId << " - " << entry->toId << " (was OPEN)" << endl; }
    else {
        cout << "Robot maintenance: " << entry->robotId << " changed from " << entry->oldStatus << " to " << entry->newStatus << endl; } }

void UndoStack::displayAll() {
    cout << endl << "---------- OPERATION HISTORY (most recent first) ----------" << endl;
    if (top == NULL) {
        cout << "History is empty." << endl;
        return; }
    UndoEntry* entry = top;
    int number = 1;
    while (entry != NULL) {
        cout << number << ". ";
        describe(entry);
        entry = entry->next;
        number++; } }
