#ifndef PLAN_H
#define PLAN_H

#include "Utils.h"

// =====================================================================
//  Picking plan structures (built in Module 5, executed in Module 6)
// =====================================================================

// one part of a route, for example robot location to a rack
struct Leg {
    int from;
    int to;
    int* path;
    int pathLength;
    int distance;
    double weight;
    double battery;
    Leg* next; };

// one pickup inside a trip
struct PlanStop {
    string rackId;
    int locationIndex;
    string productId;
    int quantity;
    double unitWeight;
    bool collected;
    PlanStop* next; };

// one trip: start, pickups, then a packing station
struct Trip {
    int number;
    int startIndex;
    int packIndex;
    PlanStop* stops;
    Leg* legs;
    int distance;
    double weight;
    double battery;
    bool routeOk;
    bool done;
    Trip* next; };

struct Plan {
    string orderId;
    string robotId;
    Trip* trips;
    int tripCount;
    int totalDistance;
    double totalBattery; };

void deleteLegs(Leg* leg);
void deletePlan(Plan* plan);

#endif
