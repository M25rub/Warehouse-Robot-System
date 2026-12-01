#include "RackList.h"

RackList::RackList() {
    head = NULL; }

RackList::~RackList() {
    while (head != NULL) {
        RackInfo* after = head->next;
        delete head;
        head = after; } }

RackInfo* RackList::find(string id) {
    RackInfo* rack = head;
    while (rack != NULL) {
        if (rack->id == id) {
            return rack; }
        rack = rack->next; }
    return NULL; }

// a rack must sit on an existing location of type RACK
string RackList::addRack(string id, string locationId, Graph& graph) {
    if (!validId(id, "RK")) {
        return "Rack ID must be RK followed by digits."; }
    if (find(id) != NULL) {
        return "Rack " + id + " already exists."; }
    int index = graph.findIndex(locationId);
    if (index == -1) {
        return "Location " + locationId + " does not exist."; }
    if (graph.nodes[index].type != "RACK") {
        return "Location " + locationId + " is not a RACK location."; }
    RackInfo* rack = new RackInfo;
    rack->id = id;
    rack->locationIndex = index;
    rack->next = NULL;
    if (head == NULL) {
        head = rack; }
    else {
        RackInfo* last = head;
        while (last->next != NULL) {
            last = last->next; }
        last->next = rack; }
    return ""; }

// loads racks, one per line: RACKID LOCATIONID
void RackList::load(string fileName, Graph& graph) {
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
        string id, locationId;
        reader >> id >> locationId;
        string error = addRack(upperText(id), upperText(locationId), graph);
        if (error == "") {
            loaded++; }
        else {
            cout << fileName << " line " << lineNumber << " skipped: " << error << endl; } }
    file.close();
    cout << "Loaded " << loaded << " racks." << endl; }

void RackList::display(Graph& graph) {
    cout << endl << "---------- STORAGE RACKS ----------" << endl;
    RackInfo* rack = head;
    while (rack != NULL) {
        cout << left << setw(6) << rack->id << " at " << graph.nodes[rack->locationIndex].id << "  (" << showName(graph.nodes[rack->locationIndex].name) << ")" << endl;
        rack = rack->next; } }
