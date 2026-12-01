#ifndef ROBOTS_H
#define ROBOTS_H

#include "Graph.h"

// =====================================================================
//  MODULE 4: Robot fleet (base class and three robot types)
// =====================================================================

class Robot {
public:
    string id;
    int location;
    double battery;
    double capacity;
    string status;
    string task;
    Robot* next;
    Robot(string robotId, int startLocation, double startBattery, double maxCapacity);
    virtual ~Robot() {}
    virtual string typeName() = 0;
    virtual double batteryRate() = 0;
    virtual bool capacityAllowed() = 0;
    virtual string capacityRule() = 0;
    virtual bool canTakeOrder(double totalWeight, double heaviestUnit, string& reason) = 0;
    bool hasActiveTask();
    bool needsCharging(); };

class Picker : public Robot {
public:
    Picker(string robotId, int startLocation, double startBattery, double maxCapacity);
    string typeName();
    double batteryRate();
    bool capacityAllowed();
    string capacityRule();
    bool canTakeOrder(double totalWeight, double heaviestUnit, string& reason); };

class Carrier : public Robot {
public:
    Carrier(string robotId, int startLocation, double startBattery, double maxCapacity);
    string typeName();
    double batteryRate();
    bool capacityAllowed();
    string capacityRule();
    bool canTakeOrder(double totalWeight, double heaviestUnit, string& reason); };

class HeavyDuty : public Robot {
public:
    HeavyDuty(string robotId, int startLocation, double startBattery, double maxCapacity);
    string typeName();
    double batteryRate();
    bool capacityAllowed();
    string capacityRule();
    bool canTakeOrder(double totalWeight, double heaviestUnit, string& reason); };

Robot* makeRobot(string type, string id, int location, double battery, double capacity);

class RobotList {
public:
    Robot* head;
    RobotList();
    ~RobotList();
    Robot* find(string id);
    string addRobot(Robot* robot);
    void displayHeader();
    void displayRobot(Robot* robot, Graph& graph);
    void displayAll(Graph& graph);
    void displayAvailable(Graph& graph);
    void load(string fileName, Graph& graph); };

#endif
