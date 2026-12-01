#ifndef INVENTORY_H
#define INVENTORY_H

#include "RackList.h"

// =====================================================================
//  MODULE 2: Product inventory in an AVL tree, racks in linked lists
// =====================================================================

// which order reserved how many units from a rack entry
struct Reservation {
    string orderId;
    int quantity;
    Reservation* next; };

// one rack holding a product (node of the product's rack list)
struct RackEntry {
    string rackId;
    int total;
    int reserved;
    Reservation* reservations;
    RackEntry* next; };

// one AVL node = one unique product
struct ProductNode {
    string id;
    string name;
    double weight;
    int reorderLevel;
    RackEntry* racks;
    ProductNode* left;
    ProductNode* right;
    int height; };

class Inventory {
public:
    ProductNode* root;
    Inventory();
    ~Inventory();
    void freeReservations(Reservation* record);
    void freeRacks(RackEntry* entry);
    void freeTree(ProductNode* node);
    int heightOf(ProductNode* node);
    void fixHeight(ProductNode* node);
    ProductNode* rotateRight(ProductNode* top);
    ProductNode* rotateLeft(ProductNode* top);
    ProductNode* balance(ProductNode* node);
    ProductNode* insertNode(ProductNode* node, ProductNode* fresh, bool& added);
    ProductNode* removeNode(ProductNode* node, string id);
    ProductNode* search(string id);
    RackEntry* findEntry(ProductNode* product, string rackId);
    RackEntry* findEntryById(string productId, string rackId);
    int totalStock(ProductNode* product);
    int availableStock(ProductNode* product);
    bool hasReservations(ProductNode* product);
    string insertProduct(string id, string name, double weight, int reorderLevel);
    string deleteProduct(string id);
    string addRackEntry(string productId, string rackId, int quantity, RackList& rackList);
    string updateQuantity(string productId, string rackId, int newQuantity, int& oldQuantity);
    string removeRackEntry(string productId, string rackId);
    void displayProductRacks(ProductNode* product, RackList& rackList, Graph& graph);
    void displayRow(ProductNode* node);
    void displayInOrder(ProductNode* node);
    void displayAll();
    void lowStockInOrder(ProductNode* node, int& found);
    void displayLowStock();
    void printTree(ProductNode* node, int depth);
    Reservation* findReservation(RackEntry* entry, string orderId);
    bool reserveStock(RackEntry* entry, string orderId, int quantity);
    bool releaseStock(RackEntry* entry, string orderId, int quantity);
    bool collectStock(RackEntry* entry, string orderId, int quantity);
    void loadProducts(string fileName);
    void loadInventory(string fileName, RackList& rackList); };

#endif
