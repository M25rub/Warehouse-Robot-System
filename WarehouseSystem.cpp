#include "WarehouseSystem.h"

void freeNeeds(Need* need) {
    while (need != NULL) {
        Need* after = need->next;
        delete need;
        need = after; } }

void freeAllocations(Allocation* item) {
    while (item != NULL) {
        Allocation* after = item->next;
        delete item;
        item = after; } }

// everything is read from files, nothing is hardcoded
void WarehouseSystem::loadAll() {
    cout << "Loading warehouse data from files..." << endl;
    graph.loadLocations("locations.txt");
    graph.loadPathways("pathways.txt");
    racks.load("racks.txt", graph);
    chargers.load("chargers.txt", graph);
    inventory.loadProducts("products.txt");
    inventory.loadInventory("inventory.txt", racks);
    robots.load("robots.txt", graph);
    orders.load("orders.txt", inventory, queue);
    cout << "Loading finished." << endl; }

void WarehouseSystem::line() {
    cout << "=====================================" << endl; }

void WarehouseSystem::run() {
    while (true) {
        cout << endl << "#############################################" << endl;
        cout << "   INTELLIGENT WAREHOUSE ROBOT SYSTEM" << endl;
        cout << "#############################################" << endl;
        cout << "1. Warehouse Layout and Pathways" << endl;
        cout << "2. Product Inventory and Storage Racks" << endl;
        cout << "3. Customer Orders" << endl;
        cout << "4. Robot Fleet" << endl;
        cout << "5. Process Next Order (Robot Assignment and Picking Plan)" << endl;
        cout << "6. Order Picking and Delivery Execution" << endl;
        cout << "7. Robot Battery and Charging" << endl;
        cout << "8. Operation History and Undo" << endl;
        cout << "0. Exit" << endl;
        int choice = readInt("Enter choice: ", 0, 8);
        if (choice == 0) {
            cout << "Goodbye." << endl;
            return; }
        if (choice == 1) {
            layoutMenu(); }
        else if (choice == 2) {
            inventoryMenu(); }
        else if (choice == 3) {
            orderMenu(); }
        else if (choice == 4) {
            robotMenu(); }
        else if (choice == 5) {
            processNextOrder(); }
        else if (choice == 6) {
            executionMenu(); }
        else if (choice == 7) {
            chargingMenu(); }
        else {
            historyMenu(); } } }
