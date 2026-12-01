#include "WarehouseSystem.h"

void WarehouseSystem::chargingMenu() {
    while (true) {
        cout << endl << "========== MODULE 7: BATTERY AND CHARGING ==========" << endl;
        cout << "1. Display all charging stations" << endl;
        cout << "2. Show robots that need charging" << endl;
        cout << "3. Find a reachable charging station for a robot" << endl;
        cout << "4. Check free slots at a station" << endl;
        cout << "5. Send robot to charging (starts or joins queue)" << endl;
        cout << "6. Start charging a robot at a chosen station" << endl;
        cout << "7. Complete charging" << endl;
        cout << "8. Remove robot from a waiting queue" << endl;
        cout << "9. Update robot battery level" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 9);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            displayStations(); }
        else if (choice == 2) {
            cout << endl << "---------- ROBOTS BELOW 20% ----------" << endl;
            int found = 0;
            Robot* robot = robots.head;
            while (robot != NULL) {
                if (robot->needsCharging()) {
                    cout << robot->id << "  battery " << fixed << setprecision(1) << robot->battery << "%  status " << robot->status << endl;
                    found++; }
                robot = robot->next; }
            if (found == 0) {
                cout << "No robot needs charging." << endl; } }
        else if (choice == 3) {
            string id = readId("Enter robot ID: ");
            Robot* robot = robots.find(id);
            if (robot == NULL) {
                cout << "Robot " << id << " was not found." << endl; }
            else {
                bool freeSlot = false;
                int distance = 0;
                ChargingStation* station = chooseStation(robot, freeSlot, distance);
                if (station == NULL) {
                    cout << "Robot " << id << " cannot reach any charging station with its battery." << endl; }
                else if (freeSlot) {
                    cout << "Nearest station with a free slot: " << station->id << " at " << graph.nodes[station->locationIndex].id << ", distance " << distance << " units." << endl; }
                else {
                    cout << "No free slot anywhere. Nearest reachable station: " << station->id << " (distance " << distance << ", " << station->waiting.size << " robot(s) waiting)." << endl; } } }
        else if (choice == 4) {
            string id = readId("Enter station ID: ");
            ChargingStation* station = chargers.find(id);
            if (station == NULL) {
                cout << "Station " << id << " was not found." << endl; }
            else if (station->freeSlots() > 0) {
                cout << "Station " << id << " has " << station->freeSlots() << " free slot(s) out of " << station->slotCount << "." << endl; }
            else {
                cout << "Station " << id << " has no free slot. " << station->waiting.size << " robot(s) waiting." << endl; } }
        else if (choice == 5) {
            sendToCharging(); }
        else if (choice == 6) {
            startAtStation(); }
        else if (choice == 7) {
            completeCharging(); }
        else if (choice == 8) {
            string id = readId("Enter robot ID: ");
            Robot* robot = robots.find(id);
            ChargingStation* station = NULL;
            if (robot != NULL) {
                station = chargers.findQueueOf(robot); }
            if (robot == NULL) {
                cout << "Robot " << id << " was not found." << endl; }
            else if (station == NULL) {
                cout << "Robot " << id << " is not waiting in any charging queue." << endl; }
            else {
                station->waiting.remove(robot);
                robot->status = "Available";
                cout << "Robot " << id << " removed from the queue of " << station->id << " and is Available." << endl; } }
        else if (choice == 9) {
            updateBattery(); } } }

void WarehouseSystem::displayStations() {
    cout << endl << "=============== CHARGING STATIONS ===============" << endl;
    ChargingStation* station = chargers.head;
    if (station == NULL) {
        cout << "No charging stations loaded." << endl; }
    while (station != NULL) {
        cout << station->id << " at " << graph.nodes[station->locationIndex].id << " | slots " << station->slotCount << " | free " << station->freeSlots() << endl;
        cout << "   Charging now: ";
        bool any = false;
        for (int i = 0; i < station->slotCount; i++) {
            if (station->slots[i] != NULL) {
                cout << station->slots[i]->id << " ";
                any = true; } }
        if (!any) {
            cout << "none"; }
        cout << endl << "   Waiting queue: ";
        station->waiting.display();
        station = station->next; } }

// nearest station with a free slot, otherwise nearest reachable station; ties by smaller id
ChargingStation* WarehouseSystem::chooseStation(Robot* robot, bool& freeSlot, int& distance) {
    ChargingStation* bestFree = NULL;
    int bestFreeDistance = 0;
    ChargingStation* bestAny = NULL;
    int bestAnyDistance = 0;
    ChargingStation* station = chargers.head;
    while (station != NULL) {
        int d = graph.distanceBetween(robot->location, station->locationIndex);
        if (d >= 0 && robot->battery >= d * robot->batteryRate()) {
            if (station->freeSlots() > 0 && (bestFree == NULL || d < bestFreeDistance || (d == bestFreeDistance && compareIds(station->id, bestFree->id) < 0))) {
                bestFree = station;
                bestFreeDistance = d; }
            if (bestAny == NULL || d < bestAnyDistance || (d == bestAnyDistance && compareIds(station->id, bestAny->id) < 0)) {
                bestAny = station;
                bestAnyDistance = d; } }
        station = station->next; }
    if (bestFree != NULL) {
        freeSlot = true;
        distance = bestFreeDistance;
        return bestFree; }
    freeSlot = false;
    distance = bestAnyDistance;
    return bestAny; }

void WarehouseSystem::startCharging(ChargingStation* station, Robot* robot) {
    for (int i = 0; i < station->slotCount; i++) {
        if (station->slots[i] == NULL) {
            station->slots[i] = robot;
            robot->status = "Charging";
            robot->location = station->locationIndex;
            cout << "Robot " << robot->id << " started charging at " << station->id << " (" << graph.nodes[station->locationIndex].id << "), slot " << i + 1 << "." << endl;
            return; } } }

// robots with an active task, charging or in maintenance cannot be charged
bool WarehouseSystem::canBeCharged(Robot* robot) {
    if (robot->hasActiveTask()) {
        cout << "Robot " << robot->id << " has an active task and cannot be charged." << endl;
        return false; }
    if (robot->status != "Available" && robot->status != "Waiting for Charging") {
        cout << "Robot " << robot->id << " is " << robot->status << " and cannot be charged." << endl;
        return false; }
    if (robot->battery >= 100) {
        cout << "Robot " << robot->id << " is already fully charged." << endl;
        return false; }
    return true; }

void WarehouseSystem::sendToCharging() {
    string id = readId("Enter robot ID: ");
    Robot* robot = robots.find(id);
    if (robot == NULL) {
        cout << "Robot " << id << " was not found." << endl;
        return; }
    if (robot->status == "Waiting for Charging") {
        cout << "Robot " << id << " is already waiting in a charging queue." << endl;
        return; }
    if (!canBeCharged(robot)) {
        return; }
    if (!robot->needsCharging()) {
        cout << "Robot " << id << " has " << fixed << setprecision(1) << robot->battery << "%, it does not need charging yet." << endl;
        if (!readYesNo("Charge it anyway? (y/n): ")) {
            return; } }
    bool freeSlot = false;
    int distance = 0;
    ChargingStation* station = chooseStation(robot, freeSlot, distance);
    if (station == NULL) {
        cout << "Robot " << id << " cannot reach any charging station with its current battery." << endl;
        if (readYesNo("Mark it Unavailable for manual handling? (y/n): ")) {
            robot->status = "Unavailable";
            cout << "Robot " << id << " is Unavailable." << endl; }
        return; }
    if (freeSlot) {
        startCharging(station, robot); }
    else {
        station->waiting.enqueue(robot);
        robot->status = "Waiting for Charging";
        cout << "No free slot. Robot " << id << " joined the queue of " << station->id << " (position " << station->waiting.size << ")." << endl; } }

void WarehouseSystem::startAtStation() {
    string id = readId("Enter robot ID: ");
    Robot* robot = robots.find(id);
    if (robot == NULL) {
        cout << "Robot " << id << " was not found." << endl;
        return; }
    if (!canBeCharged(robot)) {
        return; }
    string stationId = readId("Enter station ID: ");
    ChargingStation* station = chargers.find(stationId);
    if (station == NULL) {
        cout << "Station " << stationId << " was not found." << endl;
        return; }
    if (station->freeSlots() == 0) {
        cout << "Station " << stationId << " has no free slot. Use option 5 to join a queue." << endl;
        return; }
    int d = graph.distanceBetween(robot->location, station->locationIndex);
    if (d < 0 || robot->battery < d * robot->batteryRate()) {
        cout << "Robot " << id << " cannot reach station " << stationId << "." << endl;
        return; }
    ChargingStation* oldQueue = chargers.findQueueOf(robot);
    if (oldQueue != NULL) {
        oldQueue->waiting.remove(robot);
        cout << "Robot " << id << " left the queue of " << oldQueue->id << "." << endl; }
    startCharging(station, robot); }

// finishing a charge frees the slot and starts the next robot in that station's queue
void WarehouseSystem::completeCharging() {
    string id = readId("Enter robot ID that finished charging: ");
    Robot* robot = robots.find(id);
    if (robot == NULL) {
        cout << "Robot " << id << " was not found." << endl;
        return; }
    ChargingStation* station = chargers.findSlotOf(robot);
    if (station == NULL || robot->status != "Charging") {
        cout << "Robot " << id << " is not charging." << endl;
        return; }
    station->slots[station->slotOf(robot)] = NULL;
    robot->battery = 100;
    robot->status = "Available";
    robot->location = station->locationIndex;
    cout << "Robot " << id << " finished charging: battery 100.0%, Available at " << graph.nodes[station->locationIndex].id << "." << endl;
    while (station->waiting.size > 0 && station->freeSlots() > 0) {
        Robot* nextRobot = station->waiting.dequeue();
        cout << "Next in the FIFO queue: " << nextRobot->id << endl;
        startCharging(station, nextRobot); }
    cout << "Queue of " << station->id << " is now: ";
    station->waiting.display(); }
