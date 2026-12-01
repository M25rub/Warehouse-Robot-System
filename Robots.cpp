#include "Robots.h"

Robot::Robot(string robotId, int startLocation, double startBattery, double maxCapacity) {
    id = robotId;
    location = startLocation;
    battery = startBattery;
    capacity = maxCapacity;
    status = "Available";
    task = "";
    next = NULL; }

bool Robot::hasActiveTask() {
    return task != ""; }

bool Robot::needsCharging() {
    return battery < 20; }

Picker::Picker(string robotId, int startLocation, double startBattery, double maxCapacity) : Robot(robotId, startLocation, startBattery, maxCapacity) {}

string Picker::typeName() {
    return "Picker"; }

double Picker::batteryRate() {
    return 0.20; }

bool Picker::capacityAllowed() {
    return capacity > 0 && capacity <= 15; }

string Picker::capacityRule() {
    return "Picker capacity must be above 0 and up to 15 kg."; }

// a picker cannot lift any product heavier than 5 kg per unit
bool Picker::canTakeOrder(double totalWeight, double heaviestUnit, string& reason) {
    if (heaviestUnit > 5) {
        reason = "Picker cannot carry a product with unit weight above 5 kg.";
        return false; }
    return true; }

Carrier::Carrier(string robotId, int startLocation, double startBattery, double maxCapacity) : Robot(robotId, startLocation, startBattery, maxCapacity) {}

string Carrier::typeName() {
    return "Carrier"; }

double Carrier::batteryRate() {
    return 0.25; }

bool Carrier::capacityAllowed() {
    return capacity >= 15 && capacity <= 30; }

string Carrier::capacityRule() {
    return "Carrier capacity must be from 15 to 30 kg."; }

bool Carrier::canTakeOrder(double totalWeight, double heaviestUnit, string& reason) {
    return true; }

HeavyDuty::HeavyDuty(string robotId, int startLocation, double startBattery, double maxCapacity) : Robot(robotId, startLocation, startBattery, maxCapacity) {}

string HeavyDuty::typeName() {
    return "HeavyDuty"; }

double HeavyDuty::batteryRate() {
    return 0.35; }

bool HeavyDuty::capacityAllowed() {
    return capacity > 0 && capacity <= 60; }

string HeavyDuty::capacityRule() {
    return "Heavy-duty capacity must be above 0 and up to 60 kg."; }

// heavy-duty robots are kept for heavy orders only
bool HeavyDuty::canTakeOrder(double totalWeight, double heaviestUnit, string& reason) {
    if (totalWeight > 15 || heaviestUnit > 10) {
        return true; }
    reason = "Heavy-duty is only used for orders above 15 kg or with a unit above 10 kg.";
    return false; }

// makes the right kind of robot from the type text, NULL if type is unknown
Robot* makeRobot(string type, string id, int location, double battery, double capacity) {
    if (type == "PICKER") {
        return new Picker(id, location, battery, capacity); }
    if (type == "CARRIER") {
        return new Carrier(id, location, battery, capacity); }
    if (type == "HEAVYDUTY" || type == "HEAVY-DUTY" || type == "HEAVY_DUTY") {
        return new HeavyDuty(id, location, battery, capacity); }
    return NULL; }

RobotList::RobotList() {
    head = NULL; }

RobotList::~RobotList() {
    while (head != NULL) {
        Robot* after = head->next;
        delete head;
        head = after; } }

Robot* RobotList::find(string id) {
    Robot* robot = head;
    while (robot != NULL) {
        if (robot->id == id) {
            return robot; }
        robot = robot->next; }
    return NULL; }

// checks a new robot, the caller deletes it if an error comes back
string RobotList::addRobot(Robot* robot) {
    if (!validId(robot->id, "RB")) {
        return "Robot ID must be RB followed by digits."; }
    if (find(robot->id) != NULL) {
        return "Robot " + robot->id + " already exists."; }
    if (!robot->capacityAllowed()) {
        return robot->capacityRule(); }
    if (robot->battery < 0 || robot->battery > 100) {
        return "Battery must be from 0 to 100."; }
    if (head == NULL) {
        head = robot; }
    else {
        Robot* last = head;
        while (last->next != NULL) {
            last = last->next; }
        last->next = robot; }
    return ""; }

void RobotList::displayHeader() {
    cout << left << setw(6) << "ID" << setw(11) << "Type" << setw(10) << "Location" << setw(10) << "Battery" << setw(10) << "Capacity" << setw(22) << "Status" << "Task" << endl; }

void RobotList::displayRobot(Robot* robot, Graph& graph) {
    cout << left << setw(6) << robot->id << setw(11) << robot->typeName() << setw(10) << graph.nodes[robot->location].id << setw(10) << fixed << setprecision(1) << robot->battery << setw(10) << robot->capacity << setw(22) << robot->status;
    if (robot->task == "") {
        cout << "-"; }
    else {
        cout << robot->task; }
    if (robot->needsCharging()) {
        cout << "  [NEEDS CHARGING]"; }
    cout << endl; }

void RobotList::displayAll(Graph& graph) {
    cout << endl << "=============== ROBOT FLEET ===============" << endl;
    if (head == NULL) {
        cout << "No robots loaded." << endl;
        return; }
    displayHeader();
    Robot* robot = head;
    while (robot != NULL) {
        displayRobot(robot, graph);
        robot = robot->next; } }

void RobotList::displayAvailable(Graph& graph) {
    cout << endl << "---------- AVAILABLE ROBOTS ----------" << endl;
    displayHeader();
    int found = 0;
    Robot* robot = head;
    while (robot != NULL) {
        if (robot->status == "Available") {
            displayRobot(robot, graph);
            found++; }
        robot = robot->next; }
    if (found == 0) {
        cout << "No robot is available right now." << endl; } }

// robots.txt, one per line: ID TYPE LOCATION BATTERY CAPACITY
void RobotList::load(string fileName, Graph& graph) {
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
        string id, type, locationId, batteryText, capacityText;
        reader >> id >> type >> locationId >> batteryText >> capacityText;
        int index = graph.findIndex(upperText(locationId));
        if (index == -1) {
            cout << fileName << " line " << lineNumber << " skipped: location " << locationId << " does not exist." << endl;
            continue; }
        if (!isDecimalNumber(batteryText) || !isDecimalNumber(capacityText)) {
            cout << fileName << " line " << lineNumber << " skipped: battery or capacity is not a number." << endl;
            continue; }
        Robot* robot = makeRobot(upperText(type), upperText(id), index, textToDouble(batteryText), textToDouble(capacityText));
        if (robot == NULL) {
            cout << fileName << " line " << lineNumber << " skipped: unknown robot type " << type << "." << endl;
            continue; }
        string error = addRobot(robot);
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " rejected: " << error << endl;
            delete robot; } }
    file.close();
    cout << "Loaded " << loaded << " robots." << endl; }
