#include "WarehouseSystem.h"

void WarehouseSystem::historyMenu() {
    while (true) {
        cout << endl << "========== MODULE 8: OPERATION HISTORY AND UNDO ==========" << endl;
        cout << "1. Show most recent operation" << endl;
        cout << "2. Undo most recent operation" << endl;
        cout << "3. Discard the top entry" << endl;
        cout << "4. Show full history" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 4);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            if (history.isEmpty()) {
                cout << "History is empty." << endl; }
            else {
                cout << "Most recent: ";
                history.describe(history.top); } }
        else if (choice == 2) {
            undoLast(); }
        else if (choice == 3) {
            if (history.isEmpty()) {
                cout << "History is empty." << endl; }
            else {
                cout << "Discarded: ";
                history.describe(history.top);
                history.pop(); } }
        else if (choice == 4) {
            history.displayAll(); } } }

// an undo that would break consistency is rejected and stays on the stack
void WarehouseSystem::undoLast() {
    UndoEntry* entry = history.top;
    if (entry == NULL) {
        cout << "Nothing to undo." << endl;
        return; }
    if (entry->type == UNDO_QUANTITY) {
        RackEntry* rack = inventory.findEntryById(entry->productId, entry->rackId);
        if (rack == NULL) {
            cout << "Undo rejected: rack entry " << entry->rackId << " for " << entry->productId << " no longer exists." << endl;
            return; }
        if (entry->oldQuantity < rack->reserved) {
            cout << "Undo rejected: old quantity " << entry->oldQuantity << " is lower than the reserved quantity " << rack->reserved << "." << endl;
            return; }
        rack->total = entry->oldQuantity;
        cout << "Undone: " << entry->productId << " in " << entry->rackId << " restored to " << entry->oldQuantity << "." << endl; }
    else if (entry->type == UNDO_BLOCK) {
        int a = graph.findIndex(entry->fromId);
        int b = graph.findIndex(entry->toId);
        Edge* one = graph.findEdge(a, b);
        Edge* two = graph.findEdge(b, a);
        if (one == NULL || two == NULL) {
            cout << "Undone: pathway " << entry->fromId << " - " << entry->toId << " was removed later, nothing left to reopen." << endl; }
        else {
            one->blocked = entry->oldBlocked;
            two->blocked = entry->oldBlocked;
            cout << "Undone: pathway " << entry->fromId << " - " << entry->toId << " is OPEN again." << endl; } }
    else {
        Robot* robot = robots.find(entry->robotId);
        if (robot == NULL) {
            cout << "Undo rejected: robot " << entry->robotId << " no longer exists." << endl;
            return; }
        if (robot->hasActiveTask() || robot->status == "Charging" || robot->status == "Waiting for Charging") {
            cout << "Undo rejected: robot " << robot->id << " now has an active task or is charging." << endl;
            return; }
        robot->status = entry->oldStatus;
        cout << "Undone: robot " << robot->id << " status restored to " << entry->oldStatus << "." << endl; }
    history.pop(); }
