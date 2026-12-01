#include "Graph.h"

IntQueue::IntQueue() {
    front = NULL;
    rear = NULL; }

IntQueue::~IntQueue() {
    while (!isEmpty()) {
        dequeue(); } }

bool IntQueue::isEmpty() {
    return front == NULL; }

void IntQueue::enqueue(int value) {
    IntNode* node = new IntNode;
    node->value = value;
    node->next = NULL;
    if (rear == NULL) {
        front = node;
        rear = node; }
    else {
        rear->next = node;
        rear = node; } }

int IntQueue::dequeue() {
    if (front == NULL) {
        return -1; }
    IntNode* node = front;
    int value = node->value;
    front = front->next;
    if (front == NULL) {
        rear = NULL; }
    delete node;
    return value; }

Graph::Graph() {
    capacity = 10;
    count = 0;
    nodes = new Location[capacity]; }

// frees every edge of every location and then the location array
Graph::~Graph() {
    for (int i = 0; i < count; i++) {
        Edge* edge = nodes[i].edges;
        while (edge != NULL) {
            Edge* after = edge->next;
            delete edge;
            edge = after; } }
    delete[] nodes; }

// doubles the size of the location array when it gets full
void Graph::grow() {
    int newCapacity = capacity * 2;
    Location* bigger = new Location[newCapacity];
    for (int i = 0; i < count; i++) {
        bigger[i] = nodes[i]; }
    delete[] nodes;
    nodes = bigger;
    capacity = newCapacity; }

// gives the array position of a location id, or -1 if it is not there
int Graph::findIndex(string id) {
    for (int i = 0; i < count; i++) {
        if (nodes[i].id == id) {
            return i; } }
    return -1; }

// adds a location after checking id, type and name, returns an error or empty text
string Graph::addLocation(string id, string type, string name) {
    if (!validId(id, "L")) {
        return "Location ID must be L followed by digits (example L01)."; }
    if (findIndex(id) != -1) {
        return "Location " + id + " already exists."; }
    if (type != "RACK" && type != "PACKING" && type != "CHARGING") {
        return "Location type must be RACK, PACKING or CHARGING."; }
    if (name == "") {
        return "Location name cannot be empty."; }
    if (count == capacity) {
        grow(); }
    nodes[count].id = id;
    nodes[count].type = type;
    nodes[count].name = name;
    nodes[count].edges = NULL;
    count++;
    return ""; }

// looks for the edge from one location to another in the adjacency list
Edge* Graph::findEdge(int from, int to) {
    if (from < 0 || from >= count || to < 0 || to >= count) {
        return NULL; }
    Edge* edge = nodes[from].edges;
    while (edge != NULL) {
        if (edge->to == to) {
            return edge; }
        edge = edge->next; }
    return NULL; }

// adds an edge at the end of a location's list so file order is kept
void Graph::appendEdge(int from, int to, int distance, bool blocked) {
    Edge* edge = new Edge;
    edge->to = to;
    edge->distance = distance;
    edge->blocked = blocked;
    edge->next = NULL;
    if (nodes[from].edges == NULL) {
        nodes[from].edges = edge;
        return; }
    Edge* last = nodes[from].edges;
    while (last->next != NULL) {
        last = last->next; }
    last->next = edge; }

// adds an undirected pathway, so the edge goes into both lists
string Graph::addPathway(string first, string second, int distance, bool blocked) {
    int a = findIndex(first);
    int b = findIndex(second);
    if (a == -1) {
        return "Location " + first + " does not exist."; }
    if (b == -1) {
        return "Location " + second + " does not exist."; }
    if (a == b) {
        return "A pathway must connect two different locations."; }
    if (distance <= 0) {
        return "Distance must be greater than 0."; }
    if (findEdge(a, b) != NULL) {
        return "A pathway between " + first + " and " + second + " already exists."; }
    appendEdge(a, b, distance, blocked);
    appendEdge(b, a, distance, blocked);
    return ""; }

// removes one direction of an edge from a location's list
void Graph::deleteEdge(int from, int to) {
    Edge* edge = nodes[from].edges;
    Edge* before = NULL;
    while (edge != NULL) {
        if (edge->to == to) {
            if (before == NULL) {
                nodes[from].edges = edge->next; }
            else {
                before->next = edge->next; }
            delete edge;
            return; }
        before = edge;
        edge = edge->next; } }

// deletes a pathway completely from both adjacency lists
string Graph::removePathway(string first, string second) {
    int a = findIndex(first);
    int b = findIndex(second);
    if (a == -1 || b == -1) {
        return "Both locations must exist."; }
    if (findEdge(a, b) == NULL) {
        return "There is no pathway between " + first + " and " + second + "."; }
    deleteEdge(a, b);
    deleteEdge(b, a);
    return ""; }

// blocks or reopens a pathway on both sides, the edge itself stays in the lists
string Graph::setBlocked(string first, string second, bool value) {
    int a = findIndex(first);
    int b = findIndex(second);
    if (a == -1 || b == -1) {
        return "Both locations must exist."; }
    Edge* one = findEdge(a, b);
    Edge* two = findEdge(b, a);
    if (one == NULL || two == NULL) {
        return "There is no pathway between " + first + " and " + second + "."; }
    if (one->blocked == value) {
        if (value) {
            return "This pathway is already BLOCKED."; }
        return "This pathway is already OPEN."; }
    one->blocked = value;
    two->blocked = value;
    return ""; }

// prints one location with all its pathways
void Graph::displayNode(int index) {
    cout << left << setw(5) << nodes[index].id << " [" << setw(8) << nodes[index].type << "] " << showName(nodes[index].name) << endl;
    Edge* edge = nodes[index].edges;
    if (edge == NULL) {
        cout << "      (no pathways)" << endl; }
    while (edge != NULL) {
        cout << "      -> " << setw(5) << nodes[edge->to].id << " distance " << setw(4) << edge->distance;
        if (edge->blocked) {
            cout << "*** BLOCKED ***" << endl; }
        else {
            cout << "OPEN" << endl; }
        edge = edge->next; } }

// prints the whole warehouse layout
void Graph::display() {
    cout << endl << "=============== WAREHOUSE LAYOUT ===============" << endl;
    if (count == 0) {
        cout << "No locations loaded." << endl;
        return; }
    for (int i = 0; i < count; i++) {
        displayNode(i); }
    cout << "Total locations: " << count << endl; }

// BFS over open pathways, prints the visit order and says if end is reachable
bool Graph::isConnected(int start, int end, bool showSteps) {
    bool* seen = new bool[count];
    for (int i = 0; i < count; i++) {
        seen[i] = false; }
    IntQueue waiting;
    waiting.enqueue(start);
    seen[start] = true;
    bool found = false;
    if (showSteps) {
        cout << "BFS visit order: "; }
    while (!waiting.isEmpty()) {
        int current = waiting.dequeue();
        if (showSteps) {
            cout << nodes[current].id << " "; }
        if (current == end) {
            found = true;
            break; }
        Edge* edge = nodes[current].edges;
        while (edge != NULL) {
            if (!edge->blocked && !seen[edge->to]) {
                seen[edge->to] = true;
                waiting.enqueue(edge->to); }
            edge = edge->next; } }
    if (showSteps) {
        cout << endl; }
    delete[] seen;
    return found; }

// Dijkstra over open pathways. Equal distance is broken by fewer locations,
// then by the location that comes first in the file. Fills path and returns distance or -1.
int Graph::shortestPath(int start, int end, int* path, int& pathLength) {
    pathLength = 0;
    if (start < 0 || end < 0 || start >= count || end >= count) {
        return -1; }
    int* dist = new int[count];
    int* hops = new int[count];
    int* previous = new int[count];
    bool* done = new bool[count];
    for (int i = 0; i < count; i++) {
        dist[i] = INT_MAX;
        hops[i] = INT_MAX;
        previous[i] = -1;
        done[i] = false; }
    dist[start] = 0;
    hops[start] = 0;
    for (int round = 0; round < count; round++) {
        int pick = -1;
        for (int i = 0; i < count; i++) {
            if (!done[i] && dist[i] != INT_MAX) {
                if (pick == -1 || dist[i] < dist[pick] || (dist[i] == dist[pick] && hops[i] < hops[pick])) {
                    pick = i; } } }
        if (pick == -1) {
            break; }
        done[pick] = true;
        if (pick == end) {
            break; }
        Edge* edge = nodes[pick].edges;
        while (edge != NULL) {
            if (!edge->blocked && !done[edge->to]) {
                int newDist = dist[pick] + edge->distance;
                int newHops = hops[pick] + 1;
                if (newDist < dist[edge->to] || (newDist == dist[edge->to] && newHops < hops[edge->to])) {
                    dist[edge->to] = newDist;
                    hops[edge->to] = newHops;
                    previous[edge->to] = pick; } }
            edge = edge->next; } }
    int result = -1;
    if (dist[end] != INT_MAX) {
        result = dist[end];
        int* backwards = new int[count];
        int length = 0;
        int current = end;
        while (current != -1) {
            backwards[length] = current;
            length++;
            current = previous[current]; }
        for (int i = 0; i < length; i++) {
            path[i] = backwards[length - 1 - i]; }
        pathLength = length;
        delete[] backwards; }
    delete[] dist;
    delete[] hops;
    delete[] previous;
    delete[] done;
    return result; }

// only the shortest distance between two locations, -1 if no route
int Graph::distanceBetween(int start, int end) {
    if (start == end) {
        return 0; }
    int* path = new int[count];
    int length = 0;
    int result = shortestPath(start, end, path, length);
    delete[] path;
    return result; }

// nearest location of a type (for example PACKING), ties go to the smaller location id
int Graph::nearestOfType(int from, string type, int& bestDistance) {
    int best = -1;
    bestDistance = -1;
    for (int i = 0; i < count; i++) {
        if (nodes[i].type == type) {
            int d = distanceBetween(from, i);
            if (d >= 0) {
                if (best == -1 || d < bestDistance || (d == bestDistance && compareIds(nodes[i].id, nodes[best].id) < 0)) {
                    best = i;
                    bestDistance = d; } } } }
    return best; }

// turns a path of indexes into text like L01 -> L02 -> L06
string Graph::routeText(int* path, int length) {
    string text = "";
    for (int i = 0; i < length; i++) {
        if (i > 0) {
            text += " -> "; }
        text += nodes[path[i]].id; }
    return text; }

// loads locations, one per line: ID TYPE NAME
void Graph::loadLocations(string fileName) {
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
        string id, type, name;
        reader >> id >> type >> name;
        string error = addLocation(upperText(id), upperText(type), name);
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl; } }
    file.close();
    cout << "Loaded " << loaded << " locations." << endl; }

// loads pathways, one per line: FROM TO DISTANCE STATUS
void Graph::loadPathways(string fileName) {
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
        string first, second, distanceText, status;
        reader >> first >> second >> distanceText >> status;
        status = upperText(status);
        if (!isWholeNumber(distanceText)) {
            cout << fileName << " line " << lineNumber << " skipped: distance is not a whole number." << endl;
            continue; }
        if (status != "" && status != "OPEN" && status != "BLOCKED") {
            cout << fileName << " line " << lineNumber << " skipped: status must be OPEN or BLOCKED." << endl;
            continue; }
        string error = addPathway(upperText(first), upperText(second), textToInt(distanceText), status == "BLOCKED");
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl; } }
    file.close();
    cout << "Loaded " << loaded << " pathways." << endl; }
