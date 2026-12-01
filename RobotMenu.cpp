#include "WarehouseSystem.h"

void WarehouseSystem::robotMenu() {
    while (true) {
        cout << endl << "========== MODULE 4: ROBOT FLEET ==========" << endl;
        cout << "1. Display all robots" << endl;
        cout << "2. Display available robots" << endl;
        cout << "3. Register a new robot" << endl;
        cout << "4. Search robot by ID" << endl;
        cout << "5. Update robot battery level" << endl;
        cout << "6. Assign robot to a picking task" << endl;
        cout << "7. Release robot after task completion" << endl;
        cout << "8. Send robot to maintenance (Unavailable)" << endl;
        cout << "9. Return robot from maintenance" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 9);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            robots.displayAll(graph); }
        else if (choice == 2) {
            robots.displayAvailable(graph); }
        else if (choice == 3) {
            registerRobot(); }
        else if (choice == 4) {
            string id = readId("Enter robot ID: ");
            Robot* robot = robots.find(id);
            if (robot == NULL) {
                cout << "Robot " << id << " was not found." << endl; }
            else {
                robots.displayHeader();
                robots.displayRobot(robot, graph); } }
        else if (choice == 5) {
            updateBattery(); }
        else if (choice == 6) {
            string id = readId("Enter robot ID: ");
            Robot* robot = robots.find(id);
            if (robot == NULL) {
                cout << "Robot " << id << " was not found." << endl; }
            else if (robot->hasActiveTask()) {
                cout << "Robot " << id << " already has an active assignment (" << robot->task << "). One assignment at a time." << endl; }
            else if (robot->status != "Available") {
                cout << "Robot " << id << " is " << robot->status << " and cannot be assigned." << endl; }
            else {
                string taskId = readId("Enter picking task ID (T followed by digits, example T01): ");
                if (!validId(taskId, "T")) {
                    cout << "Task ID must be T followed by digits. Orders are assigned through Module 5." << endl; }
                else {
                    robot->task = taskId;
                    robot->status = "Assigned";
                    cout << "Robot " << id << " assigned to task " << taskId << "." << endl; } } }
        else if (choice == 7) {
            string id = readId("Enter robot ID: ");
            Robot* robot = robots.find(id);
            if (robot == NULL) {
                cout << "Robot " << id << " was not found." << endl; }
            else if (!robot->hasActiveTask()) {
                cout << "Robot " << id << " has no active task." << endl; }
            else if (robot->task[0] == 'O') {
                cout << "Robot " << id << " is working on order " << robot->task << ". Finish its trips or cancel the assignment in Module 6." << endl; }
            else {
                cout << "Task " << robot->task << " completed." << endl;
                freeRobot(id); } }
        else if (choice == 8 || choice == 9) {
            maintenance(choice == 8); } } }

void WarehouseSystem::registerRobot() {
    string id = readId("Enter robot ID (example RB10): ");
    string type = readId("Enter type (PICKER / CARRIER / HEAVYDUTY): ");
    string locationId = readId("Enter current location ID: ");
    int index = graph.findIndex(locationId);
    if (index == -1) {
        cout << "Error: location " << locationId << " does not exist." << endl;
        return; }
    double battery = readDouble("Enter battery level (0 to 100): ", 0, 100);
    double capacity = readDouble("Enter maximum capacity in kg: ", 0.1, 1000);
    Robot* robot = makeRobot(type, id, index, battery, capacity);
    if (robot == NULL) {
        cout << "Error: unknown robot type." << endl;
        return; }
    string error = robots.addRobot(robot);
    if (error == "") {
        cout << "Robot " << id << " registered." << endl; }
    else {
        cout << "Error: " << error << endl;
        delete robot; } }

void WarehouseSystem::updateBattery() {
    string id = readId("Enter robot ID: ");
    Robot* robot = robots.find(id);
    if (robot == NULL) {
        cout << "Robot " << id << " was not found." << endl;
        return; }
    double value = readDouble("Enter new battery level (0 to 100): ", 0, 100);
    robot->battery = value;
    cout << "Battery of " << id << " set to " << fixed << setprecision(1) << value << "%." << endl;
    if (robot->needsCharging()) {
        cout << "Robot " << id << " is below 20% and NEEDS CHARGING." << endl; } }

// maintenance is only allowed with no task and when not charging or waiting
void WarehouseSystem::maintenance(bool goingIn) {
    string id = readId("Enter robot ID: ");
    Robot* robot = robots.find(id);
    if (robot == NULL) {
        cout << "Robot " << id << " was not found." << endl;
        return; }
    if (robot->hasActiveTask()) {
        cout << "Robot " << id << " has an active task and cannot change maintenance status." << endl;
        return; }
    if (robot->status == "Charging" || robot->status == "Waiting for Charging") {
        cout << "Robot " << id << " is " << robot->status << " and cannot change maintenance status." << endl;
        return; }
    string oldStatus = robot->status;
    if (goingIn) {
        if (robot->status == "Unavailable") {
            cout << "Robot " << id << " is already Unavailable." << endl;
            return; }
        robot->status = "Unavailable"; }
    else {
        if (robot->status != "Unavailable") {
            cout << "Robot " << id << " is not in maintenance." << endl;
            return; }
        robot->status = "Available"; }
    UndoEntry* entry = history.makeEntry(UNDO_MAINTENANCE);
    entry->robotId = id;
    entry->oldStatus = oldStatus;
    entry->newStatus = robot->status;
    history.push(entry);
    cout << "Robot " << id << " is now " << robot->status << "." << endl; }
