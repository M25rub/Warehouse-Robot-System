#include "WarehouseSystem.h"

void WarehouseSystem::layoutMenu() {
    while (true) {
        cout << endl << "========== MODULE 1: WAREHOUSE LAYOUT AND PATHWAYS ==========" << endl;
        cout << "1. Display all locations and connections" << endl;
        cout << "2. Add a new location" << endl;
        cout << "3. Add a pathway" << endl;
        cout << "4. Remove a pathway" << endl;
        cout << "5. Block a pathway" << endl;
        cout << "6. Reopen a blocked pathway" << endl;
        cout << "7. Search location by ID" << endl;
        cout << "8. Check if two locations are connected (BFS)" << endl;
        cout << "9. Find shortest route (Dijkstra)" << endl;
        cout << "10. Display storage racks" << endl;
        cout << "0. Back to main menu" << endl;
        int choice = readInt("Enter choice: ", 0, 10);
        if (choice == 0) {
            return; }
        if (choice == 1) {
            graph.display(); }
        else if (choice == 2) {
            string id = readId("Enter new location ID (example L20): ");
            string type = readId("Enter type (RACK / PACKING / CHARGING): ");
            string name = readName("Enter location name: ");
            string error = graph.addLocation(id, type, name);
            if (error == "") {
                cout << "Location " << id << " added." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 3) {
            string first = readId("Enter first location ID: ");
            string second = readId("Enter second location ID: ");
            int distance = readInt("Enter distance (greater than 0): ", 1, 100000);
            string error = graph.addPathway(first, second, distance, false);
            if (error == "") {
                cout << "Pathway " << first << " - " << second << " added with distance " << distance << "." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 4) {
            string first = readId("Enter first location ID: ");
            string second = readId("Enter second location ID: ");
            string error = graph.removePathway(first, second);
            if (error == "") {
                cout << "Pathway " << first << " - " << second << " removed from both adjacency lists." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 5) {
            string first = readId("Enter first location ID: ");
            string second = readId("Enter second location ID: ");
            string error = graph.setBlocked(first, second, true);
            if (error == "") {
                UndoEntry* entry = history.makeEntry(UNDO_BLOCK);
                entry->fromId = first;
                entry->toId = second;
                entry->oldBlocked = false;
                history.push(entry);
                cout << "Pathway " << first << " - " << second << " is now BLOCKED." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 6) {
            string first = readId("Enter first location ID: ");
            string second = readId("Enter second location ID: ");
            string error = graph.setBlocked(first, second, false);
            if (error == "") {
                cout << "Pathway " << first << " - " << second << " is OPEN again." << endl; }
            else {
                cout << "Error: " << error << endl; } }
        else if (choice == 7) {
            string id = readId("Enter location ID: ");
            int index = graph.findIndex(id);
            if (index == -1) {
                cout << "Location " << id << " was not found." << endl; }
            else {
                graph.displayNode(index); } }
        else if (choice == 8) {
            string first = readId("Enter start location ID: ");
            string second = readId("Enter end location ID: ");
            int a = graph.findIndex(first);
            int b = graph.findIndex(second);
            if (a == -1 || b == -1) {
                cout << "Error: both locations must exist." << endl; }
            else if (graph.isConnected(a, b, true)) {
                cout << first << " and " << second << " are CONNECTED through open pathways." << endl; }
            else {
                cout << first << " and " << second << " are NOT connected (blocked pathways are ignored)." << endl; } }
        else if (choice == 9) {
            string first = readId("Enter start location ID: ");
            string second = readId("Enter end location ID: ");
            showRoute(first, second); }
        else if (choice == 10) {
            racks.display(graph); } } }

// prints the shortest route between two location ids or a clear failure message
void WarehouseSystem::showRoute(string first, string second) {
    int a = graph.findIndex(first);
    int b = graph.findIndex(second);
    if (a == -1) {
        cout << "Route request failed: location " << first << " does not exist." << endl;
        return; }
    if (b == -1) {
        cout << "Route request failed: location " << second << " does not exist." << endl;
        return; }
    int* path = new int[graph.count];
    int length = 0;
    int distance = graph.shortestPath(a, b, path, length);
    if (distance < 0) {
        cout << "No route exists between " << first << " and " << second << " (blocked pathways are ignored)." << endl; }
    else {
        cout << "Shortest route: " << graph.routeText(path, length) << endl;
        cout << "Total distance: " << distance << " units (" << length << " locations)" << endl; }
    delete[] path; }
