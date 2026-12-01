#include "WarehouseSystem.h"

Trip* WarehouseSystem::nextTrip(Plan* plan) {
    Trip* trip = plan->trips;
    while (trip != NULL) {
        if (!trip->done) {
            return trip; }
        trip = trip->next; }
    return NULL; }

void WarehouseSystem::executionMenu() {
    while (true) {
        cout << endl << "========== MODULE 6: ORDER PICKING AND DELIVERY ==========" << endl;
        cout << "1. Display assigned robot and picking plan of an order" << endl;
        cout << "2. Execute picking task of an order" << endl;
        cout << "3. List orders with an active plan" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 3);
        if (choice == 0) {
            return; }
        if (choice == 3) {
            int found = 0;
            Order* order = orders.head;
            while (order != NULL) {
                if (order->plan != NULL) {
                    cout << order->id << " (" << order->status << ") robot " << order->robotId << endl;
                    found++; }
                order = order->next; }
            if (found == 0) {
                cout << "No order has an active plan." << endl; }
            continue; }
        string id = readId("Enter order ID: ");
        Order* order = orders.find(id);
        if (order == NULL) {
            cout << "Order " << id << " was not found." << endl; }
        else if (order->plan == NULL) {
            cout << "Order " << id << " (" << order->status << ") has no active picking plan." << endl; }
        else if (choice == 1) {
            displayPlan(order->plan); }
        else {
            executeScreen(order); } } }

void WarehouseSystem::executeScreen(Order* order) {
    while (order->plan != NULL) {
        Trip* trip = nextTrip(order->plan);
        if (trip == NULL) {
            return; }
        cout << endl;
        line();
        cout << "EXECUTE PICKING TASK" << endl;
        line();
        cout << "Order ID: " << order->id << endl;
        cout << "Assigned Robot: " << order->robotId << endl;
        cout << "Trips: " << order->plan->tripCount << " (next is trip " << trip->number << ")" << endl;
        printTrip(trip);
        cout << endl << "1. Execute Trip" << endl;
        cout << "2. Recalculate Route" << endl;
        cout << "3. Cancel Assignment" << endl;
        cout << "4. Assign but not execute now" << endl;
        int choice = readInt("Enter choice: ", 1, 4);
        if (choice == 1) {
            executeTrip(order, trip); }
        else if (choice == 2) {
            recalculateRoutes(order); }
        else if (choice == 3) {
            if (readYesNo("Cancel the assignment of " + order->id + "? (y/n): ")) {
                cancelAssignment(order); } }
        else {
            cout << "Order " << order->id << " stays " << order->status << ". It can be executed later from Module 6." << endl;
            return; } } }

// every check happens before anything is changed
bool WarehouseSystem::validateTrip(Order* order, Trip* trip, Robot* robot, string& reason) {
    if (robot == NULL || robot->task != order->id) {
        reason = "the assigned robot is not working on this order.";
        return false; }
    if (!trip->routeOk) {
        reason = "the route of this trip is not valid. Choose Recalculate Route.";
        return false; }
    if (robot->location != trip->startIndex) {
        reason = "the robot is not at the start of this trip. Choose Recalculate Route.";
        return false; }
    Leg* leg = trip->legs;
    while (leg != NULL) {
        for (int i = 0; i + 1 < leg->pathLength; i++) {
            Edge* edge = graph.findEdge(leg->path[i], leg->path[i + 1]);
            if (edge == NULL || edge->blocked) {
                reason = "pathway " + graph.nodes[leg->path[i]].id + " - " + graph.nodes[leg->path[i + 1]].id + " on the planned route is blocked or removed. Choose Recalculate Route.";
                return false; } }
        leg = leg->next; }
    if (robot->battery < trip->battery + 10) {
        stringstream text;
        text << "battery " << fixed << setprecision(1) << robot->battery << "% is below the needed " << trip->battery + 10 << "% (trip plus 10% reserve). Cancel the assignment and charge the robot.";
        reason = text.str();
        return false; }
    if (trip->weight > robot->capacity + 0.000001) {
        reason = "trip weight is more than the robot capacity.";
        return false; }
    PlanStop* stop = trip->stops;
    while (stop != NULL) {
        RackEntry* entry = inventory.findEntryById(stop->productId, stop->rackId);
        if (stop->collected) {
            reason = "a stop of this trip was already collected.";
            return false; }
        if (entry == NULL) {
            reason = "rack " + stop->rackId + " no longer holds " + stop->productId + ".";
            return false; }
        Reservation* record = inventory.findReservation(entry, order->id);
        if (entry->total < stop->quantity || entry->reserved < stop->quantity || record == NULL || record->quantity < stop->quantity) {
            reason = "reserved stock of " + stop->productId + " in " + stop->rackId + " is not enough.";
            return false; }
        stop = stop->next; }
    return true; }

OrderItem* WarehouseSystem::findItem(Order* order, string productId) {
    OrderItem* item = order->items;
    while (item != NULL) {
        if (item->productId == productId) {
            return item; }
        item = item->next; }
    return NULL; }

void WarehouseSystem::executeTrip(Order* order, Trip* trip) {
    Robot* robot = robots.find(order->robotId);
    string reason;
    if (!validateTrip(order, trip, robot, reason)) {
        cout << endl << "Trip " << trip->number << " cannot start: " << reason << endl;
        cout << "No data was changed." << endl;
        return; }
    cout << endl << "Executing trip " << trip->number << " with robot " << robot->id << "..." << endl;
    PlanStop* stop = trip->stops;
    while (stop != NULL) {
        RackEntry* entry = inventory.findEntryById(stop->productId, stop->rackId);
        inventory.collectStock(entry, order->id, stop->quantity);
        stop->collected = true;
        cout << "  Collected " << stop->quantity << " x " << stop->productId << " from " << stop->rackId << endl;
        stop = stop->next; }
    robot->location = trip->packIndex;
    robot->battery -= trip->battery;
    if (robot->battery < 0) {
        robot->battery = 0; }
    stop = trip->stops;
    while (stop != NULL) {
        OrderItem* item = findItem(order, stop->productId);
        if (item != NULL) {
            item->delivered += stop->quantity; }
        stop = stop->next; }
    trip->done = true;
    cout << "  Delivered to packing station " << graph.nodes[trip->packIndex].id << ". Distance " << trip->distance << " units." << endl;
    cout << "  Robot " << robot->id << " is now at " << graph.nodes[robot->location].id << " with " << fixed << setprecision(1) << robot->battery << "% battery." << endl;
    addUpPlan(order->plan);
    if (nextTrip(order->plan) == NULL) {
        deletePlan(order->plan);
        order->plan = NULL;
        freeRobot(order->robotId);
        if (allDelivered(order)) {
            order->status = "Completed"; }
        else {
            order->status = "Partially Fulfilled"; }
        cout << "All trips finished. Order " << order->id << " is " << order->status << "." << endl; }
    else {
        order->status = "Partially Fulfilled";
        cout << "Order " << order->id << " is Partially Fulfilled. Next trip is waiting." << endl; }
    orders.displayOrder(order, inventory); }

// re-runs Dijkstra between the same stops of every unfinished trip
void WarehouseSystem::recalculateRoutes(Order* order) {
    Plan* plan = order->plan;
    Robot* robot = robots.find(plan->robotId);
    bool allOk = true;
    bool first = true;
    Trip* trip = plan->trips;
    while (trip != NULL) {
        if (!trip->done) {
            if (first) {
                trip->startIndex = robot->location;
                first = false; }
            string reason;
            if (!buildTripLegs(trip, robot, reason)) {
                allOk = false;
                cout << "Trip " << trip->number << ": " << reason << endl; } }
        trip = trip->next; }
    addUpPlan(plan);
    if (allOk) {
        cout << "Routes recalculated. New remaining distance " << plan->totalDistance << " units, battery " << fixed << setprecision(1) << plan->totalBattery << "%." << endl;
        return; }
    cout << "A planned rack or packing station is now unreachable." << endl;
    if (readYesNo("Cancel the assignment so the order can be replanned? (y/n): ")) {
        cancelAssignment(order); } }

// releases uncollected stock, frees the robot and puts the order back at the queue front
void WarehouseSystem::cancelAssignment(Order* order) {
    releaseUncollected(order->plan);
    deletePlan(order->plan);
    order->plan = NULL;
    freeRobot(order->robotId);
    order->robotId = "";
    order->status = "Pending";
    queue.enqueueFront(order);
    cout << "Assignment cancelled. Uncollected reservations released. Order " << order->id << " is Pending again at the front of the queue." << endl;
    if (anyDelivered(order)) {
        cout << "Items already delivered stay delivered." << endl; } }
