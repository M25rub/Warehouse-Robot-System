#include "WarehouseSystem.h"

void WarehouseSystem::orderMenu() {
    while (true) {
        cout << endl << "========== MODULE 3: CUSTOMER ORDERS ==========" << endl;
        cout << "1. Display all orders" << endl;
        cout << "2. Add a new customer order" << endl;
        cout << "3. Add products to a pending order" << endl;
        cout << "4. Search order by ID" << endl;
        cout << "5. Enqueue pending orders into the queue" << endl;
        cout << "6. Display pending queue (front to rear)" << endl;
        cout << "7. Peek front order and queue size" << endl;
        cout << "8. Cancel an order" << endl;
        cout << "9. Remove cancelled orders from the queue" << endl;
        cout << "10. Refresh order statuses" << endl;
        cout << "11. Display completed and pending orders" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 11);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            orders.displayAll(inventory); }
        else if (choice == 2) {
            addOrderFromKeyboard(); }
        else if (choice == 3) {
            string id = readId("Enter order ID: ");
            Order* order = orders.find(id);
            if (order == NULL) {
                cout << "Order " << id << " was not found." << endl; }
            else if (order->status != "Pending") {
                cout << "Items can only be added to a Pending order. " << id << " is " << order->status << "." << endl; }
            else {
                int count = readInt("How many products to add? ", 1, 20);
                for (int i = 0; i < count; i++) {
                    askOneItem(order); }
                orders.displayOrder(order, inventory); } }
        else if (choice == 4) {
            string id = readId("Enter order ID: ");
            Order* order = orders.find(id);
            if (order == NULL) {
                cout << "Order " << id << " was not found." << endl; }
            else {
                orders.displayOrder(order, inventory);
                if (queue.contains(id)) {
                    cout << "     This order is waiting in the pending queue." << endl; } } }
        else if (choice == 5) {
            int added = 0;
            Order* order = orders.head;
            while (order != NULL) {
                if (order->status == "Pending" && !queue.contains(order->id)) {
                    queue.enqueue(order);
                    added++; }
                order = order->next; }
            cout << added << " pending order(s) added to the rear of the queue." << endl; }
        else if (choice == 6) {
            queue.display(); }
        else if (choice == 7) {
            Order* front = queue.peek();
            if (front == NULL) {
                cout << "The queue is empty. Size: 0" << endl; }
            else {
                cout << "Front order (oldest pending):" << endl;
                orders.displayOrder(front, inventory);
                cout << "Queue size: " << queue.size << endl; } }
        else if (choice == 8) {
            string id = readId("Enter order ID to cancel: ");
            cancelOrder(id); }
        else if (choice == 9) {
            int removed = 0;
            Order* order = orders.head;
            while (order != NULL) {
                if (order->status == "Cancelled" && queue.removeOrder(order->id)) {
                    removed++; }
                order = order->next; }
            cout << removed << " cancelled order(s) removed from the queue." << endl; }
        else if (choice == 10) {
            refreshStatuses(); }
        else if (choice == 11) {
            orders.displayByStatus("Completed", inventory);
            orders.displayByStatus("Partially Fulfilled", inventory);
            orders.displayByStatus("Pending", inventory); } } }

// asks for one product and quantity and keeps asking until it is valid
void WarehouseSystem::askOneItem(Order* order) {
    while (true) {
        string productId = readId("  Product ID: ");
        int quantity = readInt("  Quantity: ", 1, 100000);
        string error = orders.addItem(order, productId, quantity, inventory);
        if (error == "") {
            cout << "  Added " << productId << " x " << quantity << endl;
            return; }
        cout << "  Error: " << error << " Try again." << endl; } }

void WarehouseSystem::addOrderFromKeyboard() {
    string id = readId("Enter new order ID (example O120): ");
    string customerId = readId("Enter customer ID (example CU40): ");
    string error = orders.checkNewOrder(id, customerId);
    if (error != "") {
        cout << "Error: " << error << endl;
        return; }
    Order* order = orders.createOrder(id, customerId);
    int count = readInt("How many different products in this order? ", 1, 20);
    for (int i = 0; i < count; i++) {
        askOneItem(order); }
    queue.enqueue(order);
    cout << "Order " << id << " added and placed at the rear of the queue." << endl;
    orders.displayOrder(order, inventory); }

bool WarehouseSystem::anyTripDone(Plan* plan) {
    if (plan == NULL) {
        return false; }
    Trip* trip = plan->trips;
    while (trip != NULL) {
        if (trip->done) {
            return true; }
        trip = trip->next; }
    return false; }

// gives back every reservation that has not been collected yet
void WarehouseSystem::releaseUncollected(Plan* plan) {
    Trip* trip = plan->trips;
    while (trip != NULL) {
        PlanStop* stop = trip->stops;
        while (stop != NULL) {
            if (!stop->collected) {
                RackEntry* entry = inventory.findEntryById(stop->productId, stop->rackId);
                inventory.releaseStock(entry, plan->orderId, stop->quantity); }
            stop = stop->next; }
        trip = trip->next; } }

// frees the robot of an order and flags low battery
void WarehouseSystem::freeRobot(string robotId) {
    Robot* robot = robots.find(robotId);
    if (robot == NULL) {
        return; }
    robot->status = "Available";
    robot->task = "";
    cout << "Robot " << robot->id << " released and is Available." << endl;
    if (robot->needsCharging()) {
        cout << "Robot " << robot->id << " battery is " << fixed << setprecision(1) << robot->battery << "%, it NEEDS CHARGING." << endl; } }

// cancellation rules from Module 3
void WarehouseSystem::cancelOrder(string id) {
    Order* order = orders.find(id);
    if (order == NULL) {
        cout << "Order " << id << " was not found." << endl;
        return; }
    if (order->status == "Cancelled") {
        cout << "Order " << id << " is already cancelled." << endl;
        return; }
    if (order->status == "Partially Fulfilled" || order->status == "Completed") {
        cout << "Order " << id << " is " << order->status << " and cannot be cancelled." << endl;
        return; }
    if (order->status == "Pending") {
        queue.removeOrder(id);
        order->status = "Cancelled";
        cout << "Order " << id << " cancelled and removed from the queue." << endl;
        return; }
    if (anyTripDone(order->plan)) {
        cout << "Order " << id << " has already started a trip and cannot be cancelled." << endl;
        return; }
    if (order->plan != NULL) {
        releaseUncollected(order->plan);
        deletePlan(order->plan);
        order->plan = NULL; }
    freeRobot(order->robotId);
    order->robotId = "";
    order->status = "Cancelled";
    cout << "Order " << id << " cancelled. All its reservations were released." << endl; }

bool WarehouseSystem::allDelivered(Order* order) {
    OrderItem* item = order->items;
    while (item != NULL) {
        if (item->delivered < item->quantity) {
            return false; }
        item = item->next; }
    return true; }

bool WarehouseSystem::anyDelivered(Order* order) {
    OrderItem* item = order->items;
    while (item != NULL) {
        if (item->delivered > 0) {
            return true; }
        item = item->next; }
    return false; }

// double checks statuses against delivered quantities
void WarehouseSystem::refreshStatuses() {
    int changed = 0;
    Order* order = orders.head;
    while (order != NULL) {
        if (order->status != "Cancelled" && order->plan == NULL) {
            if (allDelivered(order) && order->status != "Completed") {
                order->status = "Completed";
                queue.removeOrder(order->id);
                changed++; } }
        order = order->next; }
    cout << "Statuses checked. " << changed << " order(s) changed." << endl;
    cout << "(Statuses are also updated automatically after assignment and after every trip.)" << endl; }
