#include "Charging.h"

RobotQueue::RobotQueue() {
    front = NULL;
    rear = NULL;
    size = 0; }

RobotQueue::~RobotQueue() {
    while (front != NULL) {
        RobotQueueNode* after = front->next;
        delete front;
        front = after; } }

void RobotQueue::enqueue(Robot* robot) {
    RobotQueueNode* node = new RobotQueueNode;
    node->robot = robot;
    node->next = NULL;
    if (rear == NULL) {
        front = node;
        rear = node; }
    else {
        rear->next = node;
        rear = node; }
    size++; }

Robot* RobotQueue::dequeue() {
    if (front == NULL) {
        return NULL; }
    RobotQueueNode* node = front;
    Robot* robot = node->robot;
    front = front->next;
    if (front == NULL) {
        rear = NULL; }
    delete node;
    size--;
    return robot; }

bool RobotQueue::contains(Robot* robot) {
    RobotQueueNode* node = front;
    while (node != NULL) {
        if (node->robot == robot) {
            return true; }
        node = node->next; }
    return false; }

bool RobotQueue::remove(Robot* robot) {
    RobotQueueNode* node = front;
    RobotQueueNode* before = NULL;
    while (node != NULL) {
        if (node->robot == robot) {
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

void RobotQueue::display() {
    cout << "Front -> ";
    RobotQueueNode* node = front;
    while (node != NULL) {
        cout << node->robot->id << " -> ";
        node = node->next; }
    cout << "NULL" << endl; }

ChargingStation::ChargingStation(string stationId, int index, int count) {
    id = stationId;
    locationIndex = index;
    slotCount = count;
    slots = new Robot*[slotCount];
    for (int i = 0; i < slotCount; i++) {
        slots[i] = NULL; }
    next = NULL; }

ChargingStation::~ChargingStation() {
    delete[] slots; }

int ChargingStation::freeSlots() {
    int free = 0;
    for (int i = 0; i < slotCount; i++) {
        if (slots[i] == NULL) {
            free++; } }
    return free; }

int ChargingStation::slotOf(Robot* robot) {
    for (int i = 0; i < slotCount; i++) {
        if (slots[i] == robot) {
            return i; } }
    return -1; }

ChargerList::ChargerList() {
    head = NULL; }

ChargerList::~ChargerList() {
    while (head != NULL) {
        ChargingStation* after = head->next;
        delete head;
        head = after; } }

ChargingStation* ChargerList::find(string id) {
    ChargingStation* station = head;
    while (station != NULL) {
        if (station->id == id) {
            return station; }
        station = station->next; }
    return NULL; }

// finds which station queue a robot is waiting in
ChargingStation* ChargerList::findQueueOf(Robot* robot) {
    ChargingStation* station = head;
    while (station != NULL) {
        if (station->waiting.contains(robot)) {
            return station; }
        station = station->next; }
    return NULL; }

// finds which station a robot is charging at
ChargingStation* ChargerList::findSlotOf(Robot* robot) {
    ChargingStation* station = head;
    while (station != NULL) {
        if (station->slotOf(robot) != -1) {
            return station; }
        station = station->next; }
    return NULL; }

// chargers.txt, one per line: STATIONID LOCATIONID SLOTS
void ChargerList::load(string fileName, Graph& graph) {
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
        string id, locationId, slotText;
        reader >> id >> locationId >> slotText;
        id = upperText(id);
        int index = graph.findIndex(upperText(locationId));
        string error = "";
        if (!validId(id, "C")) {
            error = "station ID must be C followed by digits."; }
        else if (find(id) != NULL) {
            error = "station " + id + " already exists."; }
        else if (index == -1) {
            error = "location " + locationId + " does not exist."; }
        else if (graph.nodes[index].type != "CHARGING") {
            error = "location " + locationId + " is not a CHARGING location."; }
        else if (!isWholeNumber(slotText) || textToInt(slotText) < 1 || textToInt(slotText) > 10) {
            error = "slots must be a whole number from 1 to 10."; }
        if (error != "") {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl;
            continue; }
        ChargingStation* station = new ChargingStation(id, index, textToInt(slotText));
        if (head == NULL) {
            head = station; }
        else {
            ChargingStation* last = head;
            while (last->next != NULL) {
                last = last->next; }
            last->next = station; }
        loaded++; }
    file.close();
    cout << "Loaded " << loaded << " charging stations." << endl; }
