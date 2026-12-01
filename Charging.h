#ifndef CHARGING_H
#define CHARGING_H

#include "Robots.h"

// =====================================================================
//  MODULE 7 structures: charging stations with FIFO waiting queues
// =====================================================================

struct RobotQueueNode {
    Robot* robot;
    RobotQueueNode* next; };

class RobotQueue {
public:
    RobotQueueNode* front;
    RobotQueueNode* rear;
    int size;
    RobotQueue();
    ~RobotQueue();
    void enqueue(Robot* robot);
    Robot* dequeue();
    bool contains(Robot* robot);
    bool remove(Robot* robot);
    void display(); };

class ChargingStation {
public:
    string id;
    int locationIndex;
    int slotCount;
    Robot** slots;
    RobotQueue waiting;
    ChargingStation* next;
    ChargingStation(string stationId, int index, int count);
    ~ChargingStation();
    int freeSlots();
    int slotOf(Robot* robot); };

class ChargerList {
public:
    ChargingStation* head;
    ChargerList();
    ~ChargerList();
    ChargingStation* find(string id);
    ChargingStation* findQueueOf(Robot* robot);
    ChargingStation* findSlotOf(Robot* robot);
    void load(string fileName, Graph& graph); };

#endif
