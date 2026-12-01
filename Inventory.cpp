#include "Inventory.h"

Inventory::Inventory() {
    root = NULL; }

Inventory::~Inventory() {
    freeTree(root); }

void Inventory::freeReservations(Reservation* record) {
    while (record != NULL) {
        Reservation* after = record->next;
        delete record;
        record = after; } }

void Inventory::freeRacks(RackEntry* entry) {
    while (entry != NULL) {
        RackEntry* after = entry->next;
        freeReservations(entry->reservations);
        delete entry;
        entry = after; } }

// post order delete of the whole tree
void Inventory::freeTree(ProductNode* node) {
    if (node == NULL) {
        return; }
    freeTree(node->left);
    freeTree(node->right);
    freeRacks(node->racks);
    delete node; }

int Inventory::heightOf(ProductNode* node) {
    if (node == NULL) {
        return 0; }
    return node->height; }

void Inventory::fixHeight(ProductNode* node) {
    int leftHeight = heightOf(node->left);
    int rightHeight = heightOf(node->right);
    if (leftHeight > rightHeight) {
        node->height = leftHeight + 1; }
    else {
        node->height = rightHeight + 1; } }

ProductNode* Inventory::rotateRight(ProductNode* top) {
    ProductNode* newTop = top->left;
    ProductNode* moved = newTop->right;
    newTop->right = top;
    top->left = moved;
    fixHeight(top);
    fixHeight(newTop);
    return newTop; }

ProductNode* Inventory::rotateLeft(ProductNode* top) {
    ProductNode* newTop = top->right;
    ProductNode* moved = newTop->left;
    newTop->left = top;
    top->right = moved;
    fixHeight(top);
    fixHeight(newTop);
    return newTop; }

// checks the balance factor and does LL, LR, RR or RL rotation when needed
ProductNode* Inventory::balance(ProductNode* node) {
    fixHeight(node);
    int factor = heightOf(node->left) - heightOf(node->right);
    if (factor > 1) {
        if (heightOf(node->left->left) < heightOf(node->left->right)) {
            node->left = rotateLeft(node->left); }
        return rotateRight(node); }
    if (factor < -1) {
        if (heightOf(node->right->right) < heightOf(node->right->left)) {
            node->right = rotateRight(node->right); }
        return rotateLeft(node); }
    return node; }

ProductNode* Inventory::insertNode(ProductNode* node, ProductNode* fresh, bool& added) {
    if (node == NULL) {
        added = true;
        return fresh; }
    int result = compareIds(fresh->id, node->id);
    if (result < 0) {
        node->left = insertNode(node->left, fresh, added); }
    else if (result > 0) {
        node->right = insertNode(node->right, fresh, added); }
    else {
        added = false;
        return node; }
    return balance(node); }

// removes a node and rebalances on the way back up. Rack lists are freed before this is called.
ProductNode* Inventory::removeNode(ProductNode* node, string id) {
    if (node == NULL) {
        return NULL; }
    int result = compareIds(id, node->id);
    if (result < 0) {
        node->left = removeNode(node->left, id); }
    else if (result > 0) {
        node->right = removeNode(node->right, id); }
    else {
        if (node->left == NULL || node->right == NULL) {
            ProductNode* child = node->left;
            if (child == NULL) {
                child = node->right; }
            delete node;
            return child; }
        ProductNode* successor = node->right;
        while (successor->left != NULL) {
            successor = successor->left; }
        node->id = successor->id;
        node->name = successor->name;
        node->weight = successor->weight;
        node->reorderLevel = successor->reorderLevel;
        node->racks = successor->racks;
        successor->racks = NULL;
        node->right = removeNode(node->right, successor->id); }
    return balance(node); }

ProductNode* Inventory::search(string id) {
    ProductNode* node = root;
    while (node != NULL) {
        int result = compareIds(id, node->id);
        if (result == 0) {
            return node; }
        if (result < 0) {
            node = node->left; }
        else {
            node = node->right; } }
    return NULL; }

RackEntry* Inventory::findEntry(ProductNode* product, string rackId) {
    if (product == NULL) {
        return NULL; }
    RackEntry* entry = product->racks;
    while (entry != NULL) {
        if (entry->rackId == rackId) {
            return entry; }
        entry = entry->next; }
    return NULL; }

RackEntry* Inventory::findEntryById(string productId, string rackId) {
    return findEntry(search(productId), rackId); }

int Inventory::totalStock(ProductNode* product) {
    int sum = 0;
    RackEntry* entry = product->racks;
    while (entry != NULL) {
        sum += entry->total;
        entry = entry->next; }
    return sum; }

int Inventory::availableStock(ProductNode* product) {
    int sum = 0;
    RackEntry* entry = product->racks;
    while (entry != NULL) {
        sum += entry->total - entry->reserved;
        entry = entry->next; }
    return sum; }

bool Inventory::hasReservations(ProductNode* product) {
    RackEntry* entry = product->racks;
    while (entry != NULL) {
        if (entry->reserved > 0) {
            return true; }
        entry = entry->next; }
    return false; }

string Inventory::insertProduct(string id, string name, double weight, int reorderLevel) {
    if (!validId(id, "P")) {
        return "Product ID must be P followed by digits."; }
    if (weight <= 0) {
        return "Unit weight must be greater than 0."; }
    if (reorderLevel < 0) {
        return "Reorder level cannot be negative."; }
    ProductNode* fresh = new ProductNode;
    fresh->id = id;
    fresh->name = name;
    fresh->weight = weight;
    fresh->reorderLevel = reorderLevel;
    fresh->racks = NULL;
    fresh->left = NULL;
    fresh->right = NULL;
    fresh->height = 1;
    bool added = false;
    root = insertNode(root, fresh, added);
    if (!added) {
        delete fresh;
        return "Product " + id + " already exists."; }
    return ""; }

// a product with any reservation cannot be deleted
string Inventory::deleteProduct(string id) {
    ProductNode* product = search(id);
    if (product == NULL) {
        return "Product " + id + " was not found."; }
    if (hasReservations(product)) {
        return "Product " + id + " has reserved stock for an order and cannot be deleted."; }
    freeRacks(product->racks);
    product->racks = NULL;
    root = removeNode(root, id);
    return ""; }

string Inventory::addRackEntry(string productId, string rackId, int quantity, RackList& rackList) {
    ProductNode* product = search(productId);
    if (product == NULL) {
        return "Product " + productId + " was not found."; }
    if (rackList.find(rackId) == NULL) {
        return "Rack " + rackId + " does not exist in racks.txt."; }
    if (findEntry(product, rackId) != NULL) {
        return "Rack " + rackId + " is already listed for " + productId + "."; }
    if (quantity < 0) {
        return "Quantity cannot be negative."; }
    RackEntry* entry = new RackEntry;
    entry->rackId = rackId;
    entry->total = quantity;
    entry->reserved = 0;
    entry->reservations = NULL;
    entry->next = NULL;
    if (product->racks == NULL) {
        product->racks = entry; }
    else {
        RackEntry* last = product->racks;
        while (last->next != NULL) {
            last = last->next; }
        last->next = entry; }
    return ""; }

// manual admin change of total quantity, old value is sent back for the undo stack
string Inventory::updateQuantity(string productId, string rackId, int newQuantity, int& oldQuantity) {
    ProductNode* product = search(productId);
    if (product == NULL) {
        return "Product " + productId + " was not found."; }
    RackEntry* entry = findEntry(product, rackId);
    if (entry == NULL) {
        return "Rack " + rackId + " does not hold " + productId + "."; }
    if (newQuantity < 0) {
        return "Quantity cannot be negative."; }
    if (newQuantity < entry->reserved) {
        stringstream message;
        message << "New total cannot be lower than the reserved quantity (" << entry->reserved << ").";
        return message.str(); }
    oldQuantity = entry->total;
    entry->total = newQuantity;
    return ""; }

// only an empty rack entry with nothing reserved can be removed
string Inventory::removeRackEntry(string productId, string rackId) {
    ProductNode* product = search(productId);
    if (product == NULL) {
        return "Product " + productId + " was not found."; }
    RackEntry* entry = product->racks;
    RackEntry* before = NULL;
    while (entry != NULL && entry->rackId != rackId) {
        before = entry;
        entry = entry->next; }
    if (entry == NULL) {
        return "Rack " + rackId + " does not hold " + productId + "."; }
    if (entry->total != 0 || entry->reserved != 0) {
        return "Rack entry can only be removed when total and reserved quantity are both 0."; }
    if (before == NULL) {
        product->racks = entry->next; }
    else {
        before->next = entry->next; }
    freeReservations(entry->reservations);
    delete entry;
    return ""; }

void Inventory::displayProductRacks(ProductNode* product, RackList& rackList, Graph& graph) {
    cout << endl << "Product " << product->id << " - " << showName(product->name) << " (" << fixed << setprecision(2) << product->weight << " kg per unit, reorder level " << product->reorderLevel << ")" << endl;
    if (product->racks == NULL) {
        cout << "  This product is not stored in any rack." << endl;
        return; }
    cout << "  " << left << setw(8) << "Rack" << setw(10) << "Location" << setw(8) << "Total" << setw(10) << "Reserved" << setw(10) << "Available" << "Reservations" << endl;
    RackEntry* entry = product->racks;
    while (entry != NULL) {
        RackInfo* rack = rackList.find(entry->rackId);
        string place = "?";
        if (rack != NULL) {
            place = graph.nodes[rack->locationIndex].id; }
        cout << "  " << setw(8) << entry->rackId << setw(10) << place << setw(8) << entry->total << setw(10) << entry->reserved << setw(10) << entry->total - entry->reserved;
        Reservation* record = entry->reservations;
        if (record == NULL) {
            cout << "-"; }
        while (record != NULL) {
            cout << record->orderId << ":" << record->quantity << " ";
            record = record->next; }
        cout << endl;
        entry = entry->next; }
    cout << "  Total stock: " << totalStock(product) << "   Available stock: " << availableStock(product) << endl; }

void Inventory::displayRow(ProductNode* node) {
    int count = 0;
    RackEntry* entry = node->racks;
    while (entry != NULL) {
        count++;
        entry = entry->next; }
    cout << left << setw(7) << node->id << setw(22) << showName(node->name) << setw(9) << fixed << setprecision(2) << node->weight << setw(9) << node->reorderLevel << setw(8) << totalStock(node) << setw(11) << availableStock(node) << count << endl; }

// in order traversal prints products sorted by ID
void Inventory::displayInOrder(ProductNode* node) {
    if (node == NULL) {
        return; }
    displayInOrder(node->left);
    displayRow(node);
    displayInOrder(node->right); }

void Inventory::displayAll() {
    cout << endl << "=============== PRODUCT INVENTORY ===============" << endl;
    if (root == NULL) {
        cout << "No products in the inventory." << endl;
        return; }
    cout << left << setw(7) << "ID" << setw(22) << "Name" << setw(9) << "Kg/unit" << setw(9) << "Reorder" << setw(8) << "Total" << setw(11) << "Available" << "Racks" << endl;
    displayInOrder(root); }

void Inventory::lowStockInOrder(ProductNode* node, int& found) {
    if (node == NULL) {
        return; }
    lowStockInOrder(node->left, found);
    if (availableStock(node) < node->reorderLevel) {
        displayRow(node);
        found++; }
    lowStockInOrder(node->right, found); }

void Inventory::displayLowStock() {
    cout << endl << "---------- PRODUCTS BELOW REORDER LEVEL ----------" << endl;
    cout << left << setw(7) << "ID" << setw(22) << "Name" << setw(9) << "Kg/unit" << setw(9) << "Reorder" << setw(8) << "Total" << setw(11) << "Available" << "Racks" << endl;
    int found = 0;
    lowStockInOrder(root, found);
    if (found == 0) {
        cout << "All products are at or above their reorder level." << endl; } }

// prints the tree sideways (right side on top) so its shape and balance can be seen
void Inventory::printTree(ProductNode* node, int depth) {
    if (node == NULL) {
        return; }
    printTree(node->right, depth + 1);
    for (int i = 0; i < depth; i++) {
        cout << "        "; }
    cout << node->id << "(h" << node->height << ")" << endl;
    printTree(node->left, depth + 1); }

Reservation* Inventory::findReservation(RackEntry* entry, string orderId) {
    Reservation* record = entry->reservations;
    while (record != NULL) {
        if (record->orderId == orderId) {
            return record; }
        record = record->next; }
    return NULL; }

// reserves units for an order, the record list always adds up to the reserved number
bool Inventory::reserveStock(RackEntry* entry, string orderId, int quantity) {
    if (entry == NULL || quantity <= 0 || entry->total - entry->reserved < quantity) {
        return false; }
    entry->reserved += quantity;
    Reservation* record = findReservation(entry, orderId);
    if (record != NULL) {
        record->quantity += quantity;
        return true; }
    record = new Reservation;
    record->orderId = orderId;
    record->quantity = quantity;
    record->next = NULL;
    if (entry->reservations == NULL) {
        entry->reservations = record; }
    else {
        Reservation* last = entry->reservations;
        while (last->next != NULL) {
            last = last->next; }
        last->next = record; }
    return true; }

// gives reserved units back, removes the record when it reaches zero
bool Inventory::releaseStock(RackEntry* entry, string orderId, int quantity) {
    if (entry == NULL) {
        return false; }
    Reservation* record = findReservation(entry, orderId);
    if (record == NULL || record->quantity < quantity || entry->reserved < quantity) {
        return false; }
    record->quantity -= quantity;
    entry->reserved -= quantity;
    if (record->quantity == 0) {
        if (entry->reservations == record) {
            entry->reservations = record->next; }
        else {
            Reservation* before = entry->reservations;
            while (before->next != record) {
                before = before->next; }
            before->next = record->next; }
        delete record; }
    return true; }

// picking: total and reserved both go down by the collected amount
bool Inventory::collectStock(RackEntry* entry, string orderId, int quantity) {
    if (entry == NULL || entry->total < quantity) {
        return false; }
    if (!releaseStock(entry, orderId, quantity)) {
        return false; }
    entry->total -= quantity;
    return true; }

// products.txt, one per line: ID NAME UNITWEIGHT REORDERLEVEL
void Inventory::loadProducts(string fileName) {
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Could not open " << fileName << endl;
        return; }
    string line;
    int lineNumber = 0;
    int loaded = 0;
    while (getline(file, line)) {
        lineNumber++;
        line = trimText(line);
        if (line == "" || line[0] == '#') {
            continue; }
        stringstream reader(line);
        string id, name, weightText, reorderText;
        reader >> id >> name >> weightText >> reorderText;
        if (!isDecimalNumber(weightText) || !isWholeNumber(reorderText)) {
            cout << fileName << " line " << lineNumber << " skipped: weight or reorder level is not a number." << endl;
            continue; }
        string error = insertProduct(upperText(id), name, textToDouble(weightText), textToInt(reorderText));
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl; } }
    file.close();
    cout << "Loaded " << loaded << " products into the AVL tree." << endl; }

// inventory.txt, one per line: PRODUCTID RACKID QUANTITY
void Inventory::loadInventory(string fileName, RackList& rackList) {
    ifstream file(fileName.c_str());
    if (!file) {
        cout << "Could not open " << fileName << endl;
        return; }
    string line;
    int lineNumber = 0;
    int loaded = 0;
    while (getline(file, line)) {
        lineNumber++;
        line = trimText(line);
        if (line == "" || line[0] == '#') {
            continue; }
        stringstream reader(line);
        string productId, rackId, quantityText;
        reader >> productId >> rackId >> quantityText;
        if (!isWholeNumber(quantityText)) {
            cout << fileName << " line " << lineNumber << " skipped: quantity is not a whole number." << endl;
            continue; }
        string error = addRackEntry(upperText(productId), upperText(rackId), textToInt(quantityText), rackList);
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl; } }
    file.close();
    cout << "Loaded " << loaded << " rack stock records." << endl; }
