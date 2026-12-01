#ifndef ORDERS_H
#define ORDERS_H

#include "Inventory.h"
#include "Plan.h"

// =====================================================================
//  MODULE 3: Customer orders (linked list) and FCFS order queue
// =====================================================================

struct OrderItem {
    string productId;
    int quantity;
    int delivered;
    OrderItem* next; };

struct Order {
    string id;
    string customerId;
    OrderItem* items;
    string status;
    string robotId;
    Plan* plan;
    Order* next; };

void freeItems(OrderItem* item);
// queue node only points to an order, the order itself lives in the order list
struct QueueNode {
    Order* order;
    QueueNode* next; };

class OrderQueue {
public:
    QueueNode* front;
    QueueNode* rear;
    int size;
    OrderQueue();
    ~OrderQueue();
    void enqueue(Order* order);
    void enqueueFront(Order* order);
    Order* peek();
    bool contains(string id);
    bool removeOrder(string id);
    void display(); };

class OrderList {
public:
    Order* head;
    Order* tail;
    OrderList();
    ~OrderList();
    Order* find(string id);
    Order* createOrder(string id, string customerId);
    void removeEmptyOrder(Order* order);
    string checkNewOrder(string id, string customerId);
    string addItem(Order* order, string productId, int quantity, Inventory& inventory);
    double orderWeight(Order* order, Inventory& inventory);
    void displayOrder(Order* order, Inventory& inventory);
    void displayAll(Inventory& inventory);
    void displayByStatus(string status, Inventory& inventory);
    void load(string fileName, Inventory& inventory, OrderQueue& queue); };

#endif
