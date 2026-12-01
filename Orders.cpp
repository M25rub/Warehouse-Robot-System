#include "Orders.h"

void freeItems(OrderItem* item) {
    while (item != NULL) {
        OrderItem* after = item->next;
        delete item;
        item = after; } }

OrderQueue::OrderQueue() {
    front = NULL;
    rear = NULL;
    size = 0; }

OrderQueue::~OrderQueue() {
    while (front != NULL) {
        QueueNode* after = front->next;
        delete front;
        front = after; } }

// new orders join at the rear
void OrderQueue::enqueue(Order* order) {
    QueueNode* node = new QueueNode;
    node->order = order;
    node->next = NULL;
    if (rear == NULL) {
        front = node;
        rear = node; }
    else {
        rear->next = node;
        rear = node; }
    size++; }

// used when an assignment is cancelled, the order goes back to the front
void OrderQueue::enqueueFront(Order* order) {
    QueueNode* node = new QueueNode;
    node->order = order;
    node->next = front;
    front = node;
    if (rear == NULL) {
        rear = node; }
    size++; }

Order* OrderQueue::peek() {
    if (front == NULL) {
        return NULL; }
    return front->order; }

bool OrderQueue::contains(string id) {
    QueueNode* node = front;
    while (node != NULL) {
        if (node->order->id == id) {
            return true; }
        node = node->next; }
    return false; }

// linear O(n) scan to take an order out from anywhere in the queue
bool OrderQueue::removeOrder(string id) {
    QueueNode* node = front;
    QueueNode* before = NULL;
    while (node != NULL) {
        if (node->order->id == id) {
            if (before == NULL) {
                front = node->next; }
            else {
                before->next = node->next; }
            if (node == rear) {
                rear = before; }
            delete node;
            size--;
            return true; }
        before = node;
        node = node->next; }
    return false; }

// shows the queue from front to rear without removing anything
void OrderQueue::display() {
    cout << endl << "---------- PENDING ORDER QUEUE (front to rear) ----------" << endl;
    if (front == NULL) {
        cout << "The queue is empty." << endl;
        return; }
    QueueNode* node = front;
    cout << "Front -> ";
    while (node != NULL) {
        cout << node->order->id << " -> ";
        node = node->next; }
    cout << "NULL" << endl;
    cout << "Queue size: " << size << endl; }

OrderList::OrderList() {
    head = NULL;
    tail = NULL; }

OrderList::~OrderList() {
    while (head != NULL) {
        Order* after = head->next;
        freeItems(head->items);
        deletePlan(head->plan);
        delete head;
        head = after; } }

Order* OrderList::find(string id) {
    Order* order = head;
    while (order != NULL) {
        if (order->id == id) {
            return order; }
        order = order->next; }
    return NULL; }

// creates an empty Pending order at the end of the list
Order* OrderList::createOrder(string id, string customerId) {
    Order* order = new Order;
    order->id = id;
    order->customerId = customerId;
    order->items = NULL;
    order->status = "Pending";
    order->robotId = "";
    order->plan = NULL;
    order->next = NULL;
    if (head == NULL) {
        head = order;
        tail = order; }
    else {
        tail->next = order;
        tail = order; }
    return order; }

// removes an order that ended up with no valid items
void OrderList::removeEmptyOrder(Order* order) {
    Order* current = head;
    Order* before = NULL;
    while (current != NULL && current != order) {
        before = current;
        current = current->next; }
    if (current == NULL) {
        return; }
    if (before == NULL) {
        head = current->next; }
    else {
        before->next = current->next; }
    if (tail == current) {
        tail = before; }
    freeItems(current->items);
    delete current; }

string OrderList::checkNewOrder(string id, string customerId) {
    if (!validId(id, "O")) {
        return "Order ID must be O followed by digits."; }
    if (find(id) != NULL) {
        return "Order " + id + " already exists. Duplicate order IDs are not allowed."; }
    if (!validId(customerId, "CU")) {
        return "Customer ID must be CU followed by digits."; }
    return ""; }

// adds an item, if the product is already in the order the quantities are merged
string OrderList::addItem(Order* order, string productId, int quantity, Inventory& inventory) {
    if (order->status != "Pending") {
        return "Items can only be added to a Pending order."; }
    if (inventory.search(productId) == NULL) {
        return "Product " + productId + " does not exist in the inventory."; }
    if (quantity <= 0) {
        return "Quantity must be positive."; }
    OrderItem* item = order->items;
    while (item != NULL) {
        if (item->productId == productId) {
            item->quantity += quantity;
            return ""; }
        item = item->next; }
    OrderItem* fresh = new OrderItem;
    fresh->productId = productId;
    fresh->quantity = quantity;
    fresh->delivered = 0;
    fresh->next = NULL;
    if (order->items == NULL) {
        order->items = fresh; }
    else {
        OrderItem* last = order->items;
        while (last->next != NULL) {
            last = last->next; }
        last->next = fresh; }
    return ""; }

double OrderList::orderWeight(Order* order, Inventory& inventory) {
    double sum = 0;
    OrderItem* item = order->items;
    while (item != NULL) {
        ProductNode* product = inventory.search(item->productId);
        if (product != NULL) {
            sum += product->weight * item->quantity; }
        item = item->next; }
    return sum; }

void OrderList::displayOrder(Order* order, Inventory& inventory) {
    cout << "Order " << order->id << " | Customer " << order->customerId << " | Status: " << order->status << " | Robot: ";
    if (order->robotId == "") {
        cout << "none"; }
    else {
        cout << order->robotId; }
    cout << " | Weight: " << fixed << setprecision(1) << orderWeight(order, inventory) << " kg" << endl;
    OrderItem* item = order->items;
    while (item != NULL) {
        ProductNode* product = inventory.search(item->productId);
        string name = "(product deleted)";
        if (product != NULL) {
            name = showName(product->name); }
        cout << "     " << left << setw(6) << item->productId << setw(22) << name << " ordered " << setw(4) << item->quantity << " delivered " << item->delivered << endl;
        item = item->next; } }

void OrderList::displayAll(Inventory& inventory) {
    cout << endl << "=============== ALL ORDERS ===============" << endl;
    if (head == NULL) {
        cout << "No orders found." << endl;
        return; }
    Order* order = head;
    while (order != NULL) {
        displayOrder(order, inventory);
        order = order->next; } }

void OrderList::displayByStatus(string status, Inventory& inventory) {
    cout << endl << "---------- " << status << " ORDERS ----------" << endl;
    int found = 0;
    Order* order = head;
    while (order != NULL) {
        if (order->status == status) {
            displayOrder(order, inventory);
            found++; }
        order = order->next; }
    if (found == 0) {
        cout << "None." << endl; } }

// orders.txt, one per line: ORDERID CUSTOMERID PRODUCT QTY PRODUCT QTY ...
// orders are put in the queue in the same order as the file
void OrderList::load(string fileName, Inventory& inventory, OrderQueue& queue) {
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
        string id, customerId;
        reader >> id >> customerId;
        id = upperText(id);
        customerId = upperText(customerId);
        string error = checkNewOrder(id, customerId);
        if (error != "") {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl;
            continue; }
        Order* order = createOrder(id, customerId);
        string productId, quantityText;
        while (reader >> productId) {
            if (!(reader >> quantityText) || !isWholeNumber(quantityText)) {
                cout << fileName << " line " << lineNumber << ": quantity missing or wrong for " << productId << ", item skipped." << endl;
                break; }
            string itemError = addItem(order, upperText(productId), textToInt(quantityText), inventory);
            if (itemError != "") {
                cout << fileName << " line " << lineNumber << ": " << itemError << " Item skipped." << endl; } }
        if (order->items == NULL) {
            cout << fileName << " line " << lineNumber << " skipped: order " << id << " has no valid items." << endl;
            removeEmptyOrder(order);
            continue; }
        queue.enqueue(order);
        loaded++; }
    file.close();
    cout << "Loaded " << loaded << " orders and placed them in the queue." << endl; }
