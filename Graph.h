#ifndef GRAPH_H
#define GRAPH_H

#include "Utils.h"

// =====================================================================
//  MODULE 1: Warehouse layout as an undirected weighted graph
// =====================================================================

// one pathway stored inside a location's adjacency list
struct Edge {
    int to;
    int distance;
    bool blocked;
    Edge* next; };

// one graph node (rack location, packing station or charging location)
struct Location {
    string id;
    string type;
    string name;
    Edge* edges; };

// simple queue of numbers, used by BFS
struct IntNode {
    int value;
    IntNode* next; };

class IntQueue {
private:
    IntNode* front;
    IntNode* rear;
public:
    IntQueue();
    ~IntQueue();
    bool isEmpty();
    void enqueue(int value);
    int dequeue(); };

class Graph {
public:
    Location* nodes;
    int count;
    int capacity;
    Graph();
    ~Graph();
    void grow();
    int findIndex(string id);
    string addLocation(string id, string type, string name);
    Edge* findEdge(int from, int to);
    void appendEdge(int from, int to, int distance, bool blocked);
    string addPathway(string first, string second, int distance, bool blocked);
    void deleteEdge(int from, int to);
    string removePathway(string first, string second);
    string setBlocked(string first, string second, bool value);
    void displayNode(int index);
    void display();
    bool isConnected(int start, int end, bool showSteps);
    int shortestPath(int start, int end, int* path, int& pathLength);
    int distanceBetween(int start, int end);
    int nearestOfType(int from, string type, int& bestDistance);
    string routeText(int* path, int length);
    void loadLocations(string fileName);
    void loadPathways(string fileName); };

#endif
