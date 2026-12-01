#include "WarehouseSystem.h"

void WarehouseSystem::inventoryMenu() {
    while (true) {
        cout << endl << "========== MODULE 2: PRODUCT INVENTORY AND RACKS ==========" << endl;
        cout << "1. Display all products" << endl;
        cout << "2. Insert a new product" << endl;
        cout << "3. Delete a product" << endl;
        cout << "4. Search product by ID" << endl;
        cout << "5. Add a rack entry to a product" << endl;
        cout << "6. Update quantity of a product in a rack" << endl;
        cout << "7. Remove a rack entry" << endl;
        cout << "8. Display all racks holding a product" << endl;
        cout << "9. Total and available stock of a product" << endl;
        cout << "10. Products below reorder level" << endl;
        cout << "11. Show AVL tree structure" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 11);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            inventory.displayAll(); }
        else if (choice == 2) {
            string id = readId("Enter product ID (example P120): ");
            string name = readName("Enter product name: ");
            double weight = readDouble("Enter unit weight in kg: ", 0.01, 1000);
            int reorder = readInt("Enter reorder level: ", 0, 100000);
            string error = inventory.insertProduct(id, name, weight, reorder);
            if (error == "") {
                cout << "Product " << id << " inserted and tree rebalanced." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 3) {
            string id = readId("Enter product ID to delete: ");
            string error = inventory.deleteProduct(id);
            if (error == "") {
                cout << "Product " << id << " deleted and tree rebalanced." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 4 || choice == 8) {
            string id = readId("Enter product ID: ");
            ProductNode* product = inventory.search(id);
            if (product == NULL) {
                cout << "Product " << id << " was not found." << endl; }
            else {
                inventory.displayProductRacks(product, racks, graph); } }
        else if (choice == 5) {
            string id = readId("Enter product ID: ");
            string rackId = readId("Enter rack ID: ");
            int quantity = readInt("Enter quantity: ", 0, 1000000);
            string error = inventory.addRackEntry(id, rackId, quantity, racks);
            if (error == "") {
                cout << "Rack " << rackId << " added to " << id << "." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 6) {
            string id = readId("Enter product ID: ");
            string rackId = readId("Enter rack ID: ");
            int quantity = readInt("Enter new total quantity: ", 0, 1000000);
            int oldQuantity = 0;
            string error = inventory.updateQuantity(id, rackId, quantity, oldQuantity);
            if (error == "") {
                UndoEntry* entry = history.makeEntry(UNDO_QUANTITY);
                entry->productId = id;
                entry->rackId = rackId;
                entry->oldQuantity = oldQuantity;
                entry->newQuantity = quantity;
                history.push(entry);
                cout << "Quantity of " << id << " in " << rackId << " changed from " << oldQuantity << " to " << quantity << "." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 7) {
            string id = readId("Enter product ID: ");
            string rackId = readId("Enter rack ID: ");
            string error = inventory.removeRackEntry(id, rackId);
            if (error == "") {
                cout << "Rack entry removed." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 9) {
            string id = readId("Enter product ID: ");
            ProductNode* product = inventory.search(id);
            if (product == NULL) {
                cout << "Product " << id << " was not found." << endl; }
            else {
                cout << "Total stock of " << id << ": " << inventory.totalStock(product) << endl;
                cout << "Available stock of " << id << ": " << inventory.availableStock(product) << endl; } }
        else if (choice == 10) {
            inventory.displayLowStock(); }
        else if (choice == 11) {
            cout << endl << "AVL tree (turn your head left, root is on the far left):" << endl;
            if (inventory.root == NULL) {
                cout << "(empty)" << endl; }
            inventory.printTree(inventory.root, 0); } } }
