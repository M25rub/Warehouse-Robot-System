#ifndef WAREHOUSESYSTEM_H
#define WAREHOUSESYSTEM_H

#include "Orders.h"
#include "Charging.h"
#include "UndoStack.h"

// =====================================================================
//  The full system: connects all modules and runs the menus
// =====================================================================

// what an order still needs while a plan is being made
struct Need {
    string productId;
    int quantity;
    int available;
    double unitWeight;
    Need* next; };

// stock chosen from one rack for one product
struct Allocation {
    string rackId;
    int locationIndex;
    string productId;
    int quantity;
    double unitWeight;
    Allocation* next; };

void freeNeeds(Need* need);
void freeAllocations(Allocation* item);

class WarehouseSystem {
public:
    Graph graph;
    RackList racks;
    Inventory inventory;
    OrderList orders;
    OrderQueue queue;
    RobotList robots;
    ChargerList chargers;
    UndoStack history;
    void loadAll();
    void line();
    void layoutMenu();
    void showRoute(string first, string second);
    void inventoryMenu();
    void orderMenu();
    void askOneItem(Order* order);
    void addOrderFromKeyboard();
    bool anyTripDone(Plan* plan);
    void releaseUncollected(Plan* plan);
    void freeRobot(string robotId);
    void cancelOrder(string id);
    bool allDelivered(Order* order);
    bool anyDelivered(Order* order);
    void refreshStatuses();
    void robotMenu();
    void registerRobot();
    void updateBattery();
    void maintenance(bool goingIn);
    bool makeNeeds(Order* order, Need*& needs, bool& shortage, string& message);
    bool allocateProduct(Need* need, int reference, Allocation*& list, Allocation*& last, string& reason);
    Trip* addTrip(Plan* plan, int startIndex);
    void addStop(Trip* trip, Allocation* source, int quantity);
    bool addLeg(Trip* trip, Robot* robot, int from, int to, double carried, string& reason);
    bool buildTripLegs(Trip* trip, Robot* robot, string& reason);
    void addUpPlan(Plan* plan);
    Plan* buildPlan(Order* order, Need* needs, Robot* robot, string& reason);
    bool betterPlan(Plan* fresh, Plan* best);
    void printTrip(Trip* trip);
    void displayPlan(Plan* plan);
    bool reservePlan(Plan* plan);
    void processNextOrder();
    void assignOrder(Order* order, Need* needs);
    Trip* nextTrip(Plan* plan);
    void executionMenu();
    void executeScreen(Order* order);
    bool validateTrip(Order* order, Trip* trip, Robot* robot, string& reason);
    OrderItem* findItem(Order* order, string productId);
    void executeTrip(Order* order, Trip* trip);
    void recalculateRoutes(Order* order);
    void cancelAssignment(Order* order);
    void chargingMenu();
    void displayStations();
    ChargingStation* chooseStation(Robot* robot, bool& freeSlot, int& distance);
    void startCharging(ChargingStation* station, Robot* robot);
    bool canBeCharged(Robot* robot);
    void sendToCharging();
    void startAtStation();
    void completeCharging();
    void historyMenu();
    void undoLast();
    void run(); };

#endif
