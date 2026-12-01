#ifndef RACKLIST_H
#define RACKLIST_H

#include "Graph.h"

// ---------------- registry of racks (which rack stands at which location) ----------------

struct RackInfo {
    string id;
    int locationIndex;
    RackInfo* next; };

class RackList {
public:
    RackInfo* head;
    RackList();
    ~RackList();
    RackInfo* find(string id);
    string addRack(string id, string locationId, Graph& graph);
    void load(string fileName, Graph& graph);
    void display(Graph& graph); };

#endif
