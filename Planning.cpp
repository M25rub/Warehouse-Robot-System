#include "WarehouseSystem.h"

// works out what each item still needs and whether stock is short
bool WarehouseSystem::makeNeeds(Order* order, Need*& needs, bool& shortage, string& message) {
    needs = NULL;
    shortage = false;
    message = "";
    Need* last = NULL;
    OrderItem* item = order->items;
    while (item != NULL) {
        int remaining = item->quantity - item->delivered;
        if (remaining > 0) {
            ProductNode* product = inventory.search(item->productId);
            if (product == NULL) {
                message = "Product " + item->productId + " of order " + order->id + " no longer exists.";
                freeNeeds(needs);
                needs = NULL;
                return false; }
            Need* need = new Need;
            need->productId = item->productId;
            need->quantity = remaining;
            need->available = inventory.availableStock(product);
            need->unitWeight = product->weight;
            need->next = NULL;
            if (need->available < remaining) {
                shortage = true;
                stringstream text;
                text << "  Shortage: " << item->productId << " needs " << remaining << " but only " << need->available << " available." << endl;
                message += text.str(); }
            if (last == NULL) {
                needs = need; }
            else {
                last->next = need; }
            last = need; }
        item = item->next; }
    if (needs == NULL) {
        message = "Order " + order->id + " has nothing left to deliver.";
        return false; }
    return true; }

// Module 2 rack allocation rule for one product from a reference location
bool WarehouseSystem::allocateProduct(Need* need, int reference, Allocation*& list, Allocation*& last, string& reason) {
    ProductNode* product = inventory.search(need->productId);
    int remaining = need->quantity;
    while (remaining > 0) {
        RackEntry* bestFull = NULL;
        int bestFullDistance = 0;
        RackEntry* bestAny = NULL;
        int bestAnyDistance = 0;
        RackEntry* entry = product->racks;
        while (entry != NULL) {
            int available = entry->total - entry->reserved;
            bool used = false;
            Allocation* check = list;
            while (check != NULL) {
                if (check->productId == need->productId && check->rackId == entry->rackId) {
                    used = true; }
                check = check->next; }
            RackInfo* rack = racks.find(entry->rackId);
            if (available > 0 && !used && rack != NULL) {
                int d = graph.distanceBetween(reference, rack->locationIndex);
                if (d >= 0) {
                    if (available >= remaining) {
                        if (bestFull == NULL || d < bestFullDistance || (d == bestFullDistance && available > bestFull->total - bestFull->reserved) || (d == bestFullDistance && available == bestFull->total - bestFull->reserved && compareIds(entry->rackId, bestFull->rackId) < 0)) {
                            bestFull = entry;
                            bestFullDistance = d; } }
                    if (bestAny == NULL || d < bestAnyDistance || (d == bestAnyDistance && available > bestAny->total - bestAny->reserved) || (d == bestAnyDistance && available == bestAny->total - bestAny->reserved && compareIds(entry->rackId, bestAny->rackId) < 0)) {
                        bestAny = entry;
                        bestAnyDistance = d; } } }
            entry = entry->next; }
        RackEntry* chosen = bestFull;
        if (chosen == NULL) {
            chosen = bestAny; }
        if (chosen == NULL) {
            stringstream text;
            text << "not enough reachable stock of " << need->productId << " (" << remaining << " units short)";
            reason = text.str();
            return false; }
        int take = chosen->total - chosen->reserved;
        if (take > remaining) {
            take = remaining; }
        Allocation* fresh = new Allocation;
        fresh->rackId = chosen->rackId;
        fresh->locationIndex = racks.find(chosen->rackId)->locationIndex;
        fresh->productId = need->productId;
        fresh->quantity = take;
        fresh->unitWeight = need->unitWeight;
        fresh->next = NULL;
        if (last == NULL) {
            list = fresh; }
        else {
            last->next = fresh; }
        last = fresh;
        remaining -= take; }
    return true; }

// makes a new empty trip and adds it to the end of the plan
Trip* WarehouseSystem::addTrip(Plan* plan, int startIndex) {
    Trip* trip = new Trip;
    trip->number = plan->tripCount + 1;
    trip->startIndex = startIndex;
    trip->packIndex = -1;
    trip->stops = NULL;
    trip->legs = NULL;
    trip->distance = 0;
    trip->weight = 0;
    trip->battery = 0;
    trip->routeOk = false;
    trip->done = false;
    trip->next = NULL;
    if (plan->trips == NULL) {
        plan->trips = trip; }
    else {
        Trip* last = plan->trips;
        while (last->next != NULL) {
            last = last->next; }
        last->next = trip; }
    plan->tripCount++;
    return trip; }

void WarehouseSystem::addStop(Trip* trip, Allocation* source, int quantity) {
    PlanStop* stop = new PlanStop;
    stop->rackId = source->rackId;
    stop->locationIndex = source->locationIndex;
    stop->productId = source->productId;
    stop->quantity = quantity;
    stop->unitWeight = source->unitWeight;
    stop->collected = false;
    stop->next = NULL;
    if (trip->stops == NULL) {
        trip->stops = stop; }
    else {
        PlanStop* last = trip->stops;
        while (last->next != NULL) {
            last = last->next; }
        last->next = stop; } }

// one route leg with Dijkstra, battery uses the weight carried on that leg
bool WarehouseSystem::addLeg(Trip* trip, Robot* robot, int from, int to, double carried, string& reason) {
    int* buffer = new int[graph.count];
    int length = 0;
    int distance = graph.shortestPath(from, to, buffer, length);
    if (distance < 0) {
        reason = "no open route from " + graph.nodes[from].id + " to " + graph.nodes[to].id;
        delete[] buffer;
        return false; }
    Leg* leg = new Leg;
    leg->from = from;
    leg->to = to;
    leg->pathLength = length;
    leg->path = new int[length];
    for (int i = 0; i < length; i++) {
        leg->path[i] = buffer[i]; }
    leg->distance = distance;
    leg->weight = carried;
    leg->battery = distance * robot->batteryRate() * (1 + 0.5 * carried / robot->capacity);
    leg->next = NULL;
    delete[] buffer;
    if (trip->legs == NULL) {
        trip->legs = leg; }
    else {
        Leg* last = trip->legs;
        while (last->next != NULL) {
            last = last->next; }
        last->next = leg; }
    trip->distance += distance;
    trip->battery += leg->battery;
    return true; }

// builds all legs of a trip: start -> racks in order -> packing station
bool WarehouseSystem::buildTripLegs(Trip* trip, Robot* robot, string& reason) {
    deleteLegs(trip->legs);
    trip->legs = NULL;
    trip->distance = 0;
    trip->battery = 0;
    trip->routeOk = false;
    int current = trip->startIndex;
    double carried = 0;
    PlanStop* stop = trip->stops;
    while (stop != NULL) {
        if (stop->locationIndex != current) {
            if (!addLeg(trip, robot, current, stop->locationIndex, carried, reason)) {
                return false; }
            current = stop->locationIndex; }
        carried += stop->quantity * stop->unitWeight;
        stop = stop->next; }
    if (!addLeg(trip, robot, current, trip->packIndex, carried, reason)) {
        return false; }
    trip->weight = carried;
    trip->routeOk = true;
    return true; }

void WarehouseSystem::addUpPlan(Plan* plan) {
    plan->totalDistance = 0;
    plan->totalBattery = 0;
    Trip* trip = plan->trips;
    while (trip != NULL) {
        if (!trip->done) {
            plan->totalDistance += trip->distance;
            plan->totalBattery += trip->battery; }
        trip = trip->next; } }

// the nearest-reachable-rack heuristic for one robot, NULL with a reason if it cannot work
Plan* WarehouseSystem::buildPlan(Order* order, Need* needs, Robot* robot, string& reason) {
    // step 1: allocate stock from racks for every product
    Allocation* allocations = NULL;
    Allocation* lastAllocation = NULL;
    Need* need = needs;
    while (need != NULL) {
        if (!allocateProduct(need, robot->location, allocations, lastAllocation, reason)) {
            freeAllocations(allocations);
            return NULL; }
        need = need->next; }

    // step 2: visit order, always the nearest rack that still has something to collect
    Allocation* ordered = NULL;
    Allocation* orderedLast = NULL;
    int current = robot->location;
    while (allocations != NULL) {
        string bestRack = "";
        int bestLocation = -1;
        int bestDistance = 0;
        Allocation* look = allocations;
        while (look != NULL) {
            int d = graph.distanceBetween(current, look->locationIndex);
            if (d >= 0 && (bestRack == "" || d < bestDistance || (d == bestDistance && compareIds(look->rackId, bestRack) < 0))) {
                bestRack = look->rackId;
                bestLocation = look->locationIndex;
                bestDistance = d; }
            look = look->next; }
        if (bestRack == "") {
            reason = "a planned rack cannot be reached";
            freeAllocations(allocations);
            freeAllocations(ordered);
            return NULL; }
        Allocation* item = allocations;
        Allocation* before = NULL;
        while (item != NULL) {
            Allocation* after = item->next;
            if (item->rackId == bestRack) {
                if (before == NULL) {
                    allocations = after; }
                else {
                    before->next = after; }
                item->next = NULL;
                if (orderedLast == NULL) {
                    ordered = item; }
                else {
                    orderedLast->next = item; }
                orderedLast = item; }
            else {
                before = item; }
            item = after; }
        current = bestLocation; }

    // step 3: split into trips by robot capacity, whole units only
    Plan* plan = new Plan;
    plan->orderId = order->id;
    plan->robotId = robot->id;
    plan->trips = NULL;
    plan->tripCount = 0;
    plan->totalDistance = 0;
    plan->totalBattery = 0;
    Trip* trip = addTrip(plan, robot->location);
    double load = 0;
    int lastPlace = robot->location;
    bool failed = false;
    Allocation* source = ordered;
    while (source != NULL && !failed) {
        int left = source->quantity;
        while (left > 0) {
            int fit = (int)((robot->capacity - load) / source->unitWeight + 0.000001);
            if (fit <= 0) {
                int packDistance = 0;
                int pack = graph.nearestOfType(lastPlace, "PACKING", packDistance);
                if (pack == -1) {
                    reason = "no packing station can be reached";
                    failed = true;
                    break; }
                trip->packIndex = pack;
                trip = addTrip(plan, pack);
                load = 0;
                lastPlace = pack;
                continue; }
            int take = left;
            if (fit < take) {
                take = fit; }
            addStop(trip, source, take);
            load += take * source->unitWeight;
            left -= take;
            lastPlace = source->locationIndex; }
        source = source->next; }
    freeAllocations(ordered);
    if (!failed) {
        // step 4: after the last pickup go to the nearest packing station
        int packDistance = 0;
        int pack = graph.nearestOfType(lastPlace, "PACKING", packDistance);
        if (pack == -1) {
            reason = "no packing station can be reached";
            failed = true; }
        trip->packIndex = pack; }

    // step 5: routes, distance and battery leg by leg
    Trip* each = plan->trips;
    while (each != NULL && !failed) {
        if (!buildTripLegs(each, robot, reason)) {
            failed = true; }
        each = each->next; }
    if (failed) {
        deletePlan(plan);
        return NULL; }
    addUpPlan(plan);
    return plan; }

// selection rule: fewer trips, then shorter distance, then smaller robot id
bool WarehouseSystem::betterPlan(Plan* fresh, Plan* best) {
    if (best == NULL) {
        return true; }
    if (fresh->tripCount != best->tripCount) {
        return fresh->tripCount < best->tripCount; }
    if (fresh->totalDistance != best->totalDistance) {
        return fresh->totalDistance < best->totalDistance; }
    return compareIds(fresh->robotId, best->robotId) < 0; }

void WarehouseSystem::printTrip(Trip* trip) {
    cout << "Trip " << trip->number;
    if (trip->done) {
        cout << "  [DONE]"; }
    cout << ":" << endl;
    cout << "Start: " << graph.nodes[trip->startIndex].id << endl;
    string lastRack = "";
    PlanStop* stop = trip->stops;
    while (stop != NULL) {
        if (stop->rackId != lastRack) {
            cout << "Visit Rack " << stop->rackId << " (" << graph.nodes[stop->locationIndex].id << ")" << endl;
            lastRack = stop->rackId; }
        cout << "   Collect " << stop->productId << ": " << stop->quantity << " units";
        if (stop->collected) {
            cout << "  (collected)"; }
        cout << endl;
        stop = stop->next; }
    cout << "Destination: Packing Station " << graph.nodes[trip->packIndex].id << endl;
    cout << "Routes:" << endl;
    Leg* leg = trip->legs;
    while (leg != NULL) {
        cout << "   " << graph.routeText(leg->path, leg->pathLength) << "  | distance " << leg->distance << ", carrying " << fixed << setprecision(1) << leg->weight << " kg, battery " << leg->battery << "%" << endl;
        leg = leg->next; }
    if (!trip->routeOk) {
        cout << "   (route not valid, recalculate needed)" << endl; }
    cout << "Total Distance: " << trip->distance << " units" << endl;
    cout << "Total Weight: " << fixed << setprecision(1) << trip->weight << " kg" << endl;
    cout << "Estimated Battery Consumption: " << trip->battery << "%" << endl; }

void WarehouseSystem::displayPlan(Plan* plan) {
    Robot* robot = robots.find(plan->robotId);
    cout << endl;
    line();
    cout << "PICKING PLAN" << endl;
    line();
    cout << "Order ID: " << plan->orderId << endl;
    cout << "Assigned Robot: " << plan->robotId;
    if (robot != NULL) {
        cout << " (" << robot->typeName() << ", capacity " << fixed << setprecision(1) << robot->capacity << " kg, battery " << robot->battery << "%, at " << graph.nodes[robot->location].id << ")"; }
    cout << endl << "-------------------------------------" << endl;
    Trip* trip = plan->trips;
    while (trip != NULL) {
        printTrip(trip);
        cout << "-------------------------------------" << endl;
        trip = trip->next; }
    cout << "Number of trips: " << plan->tripCount << endl;
    cout << "Total remaining distance: " << plan->totalDistance << " units" << endl;
    cout << "Total estimated battery: " << fixed << setprecision(1) << plan->totalBattery << "%  (needs at least " << plan->totalBattery + 10 << "% with the 10% reserve)" << endl; }

// all or nothing: if any stop fails, the ones already reserved are undone
bool WarehouseSystem::reservePlan(Plan* plan) {
    int done = 0;
    bool ok = true;
    Trip* trip = plan->trips;
    while (trip != NULL && ok) {
        PlanStop* stop = trip->stops;
        while (stop != NULL && ok) {
            RackEntry* entry = inventory.findEntryById(stop->productId, stop->rackId);
            if (inventory.reserveStock(entry, plan->orderId, stop->quantity)) {
                done++; }
            else {
                ok = false; }
            stop = stop->next; }
        trip = trip->next; }
    if (ok) {
        return true; }
    trip = plan->trips;
    while (trip != NULL && done > 0) {
        PlanStop* stop = trip->stops;
        while (stop != NULL && done > 0) {
            RackEntry* entry = inventory.findEntryById(stop->productId, stop->rackId);
            inventory.releaseStock(entry, plan->orderId, stop->quantity);
            done--;
            stop = stop->next; }
        trip = trip->next; }
    return false; }

// takes the oldest pending order that can be served, skipping shortages
void WarehouseSystem::processNextOrder() {
    cout << endl << "========== MODULE 5: ROBOT ASSIGNMENT AND PICKING PLAN ==========" << endl;
    if (queue.size == 0) {
        cout << "There are no pending orders in the queue." << endl;
        return; }
    QueueNode* node = queue.front;
    while (node != NULL) {
        Order* order = node->order;
        node = node->next;
        cout << endl << "Checking order " << order->id << " (front side of the queue first)..." << endl;
        Need* needs = NULL;
        bool shortage = false;
        string message;
        if (!makeNeeds(order, needs, shortage, message)) {
            cout << message << " Skipping it." << endl;
            continue; }
        if (shortage) {
            cout << "Order " << order->id << " cannot be fully reserved:" << endl << message;
            if (!readYesNo("Reserve only the available quantity for this order? (y/n): ")) {
                cout << "Order " << order->id << " stays Pending and keeps its place in the queue. Trying the next order." << endl;
                freeNeeds(needs);
                continue; }
            Need* kept = NULL;
            Need* keptLast = NULL;
            Need* need = needs;
            while (need != NULL) {
                Need* after = need->next;
                if (need->quantity > need->available) {
                    need->quantity = need->available; }
                if (need->quantity > 0) {
                    need->next = NULL;
                    if (keptLast == NULL) {
                        kept = need; }
                    else {
                        keptLast->next = need; }
                    keptLast = need; }
                else {
                    delete need; }
                need = after; }
            needs = kept;
            if (needs == NULL) {
                cout << "Nothing of order " << order->id << " is available. Trying the next order." << endl;
                continue; } }
        assignOrder(order, needs);
        freeNeeds(needs);
        return; }
    cout << endl << "No order in the queue could be processed right now." << endl; }

// tries every robot, keeps the best feasible plan, then asks for confirmation
void WarehouseSystem::assignOrder(Order* order, Need* needs) {
    double totalWeight = 0;
    double heaviest = 0;
    Need* need = needs;
    while (need != NULL) {
        totalWeight += need->quantity * need->unitWeight;
        if (need->unitWeight > heaviest) {
            heaviest = need->unitWeight; }
        need = need->next; }
    cout << "Order " << order->id << ": weight to move " << fixed << setprecision(1) << totalWeight << " kg, heaviest unit " << heaviest << " kg" << endl;
    cout << "Comparing robots:" << endl;
    Plan* best = NULL;
    int busy = 0;
    int eligibilityFail = 0;
    int capacityFail = 0;
    int batteryFail = 0;
    int routeFail = 0;
    Robot* robot = robots.head;
    while (robot != NULL) {
        string why;
        if (robot->status != "Available" || robot->hasActiveTask()) {
            busy++;
            cout << "  " << robot->id << ": skipped, status is " << robot->status << endl; }
        else if (!robot->canTakeOrder(totalWeight, heaviest, why)) {
            eligibilityFail++;
            cout << "  " << robot->id << ": not eligible, " << why << endl; }
        else if (heaviest > robot->capacity) {
            capacityFail++;
            cout << "  " << robot->id << ": capacity " << robot->capacity << " kg cannot carry a single unit of " << heaviest << " kg" << endl; }
        else {
            Plan* plan = buildPlan(order, needs, robot, why);
            if (plan == NULL) {
                routeFail++;
                cout << "  " << robot->id << ": no plan, " << why << endl; }
            else if (robot->battery < plan->totalBattery + 10) {
                batteryFail++;
                cout << "  " << robot->id << ": " << plan->tripCount << " trip(s), " << plan->totalDistance << " units, needs " << plan->totalBattery + 10 << "% battery but has " << robot->battery << "%" << endl;
                deletePlan(plan); }
            else {
                cout << "  " << robot->id << ": feasible, " << plan->tripCount << " trip(s), " << plan->totalDistance << " units, battery " << plan->totalBattery << "%" << endl;
                if (betterPlan(plan, best)) {
                    deletePlan(best);
                    best = plan; }
                else {
                    deletePlan(plan); } } }
        robot = robot->next; }
    if (best == NULL) {
        cout << endl << "No robot can take order " << order->id << " right now. Reasons:" << endl;
        if (busy > 0) {
            cout << "  - " << busy << " robot(s) not available" << endl; }
        if (eligibilityFail > 0) {
            cout << "  - " << eligibilityFail << " robot(s) failed the type eligibility rule" << endl; }
        if (capacityFail > 0) {
            cout << "  - " << capacityFail << " robot(s) do not have enough capacity" << endl; }
        if (routeFail > 0) {
            cout << "  - " << routeFail << " robot(s) could not reach the stock or a packing station" << endl; }
        if (batteryFail > 0) {
            cout << "  - " << batteryFail << " robot(s) have too little battery. Suggestion: charge them in Module 7." << endl; }
        cout << "Order " << order->id << " stays Pending in the queue." << endl;
        return; }
    cout << endl << "Selected robot: " << best->robotId << " (fewest trips, then shortest distance, then smallest ID)" << endl;
    displayPlan(best);
    if (!readYesNo("Confirm this plan and reserve the stock? (y/n): ")) {
        deletePlan(best);
        cout << "Plan discarded. Order " << order->id << " stays Pending." << endl;
        return; }
    if (!reservePlan(best)) {
        deletePlan(best);
        cout << "Reservation failed, nothing was reserved. Order " << order->id << " stays Pending." << endl;
        return; }
    queue.removeOrder(order->id);
    order->status = "Reserved";
    cout << "Stock reserved. Order " << order->id << " is Reserved." << endl;
    Robot* chosen = robots.find(best->robotId);
    chosen->status = "Assigned";
    chosen->task = order->id;
    order->robotId = chosen->id;
    order->plan = best;
    order->status = "Assigned";
    cout << "Robot " << chosen->id << " is Assigned. Order " << order->id << " is Assigned." << endl;
    executeScreen(order); }
