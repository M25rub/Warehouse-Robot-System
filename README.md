# Intelligent Warehouse Robot and Automated Order Fulfillment System

CL2001 Data Structures - BCS 3, Fall 2026 - Semester Project

A console-based, menu-driven C++ program. It manages a warehouse layout, product inventory, customer orders, a robot fleet, picking plans, trip execution, battery charging and an undo history. All data structures are written by hand, with no STL containers.

---

## 1. How to run (Visual Studio)

1. Create an **Empty Project** (C++) in Visual Studio.
2. Right-click **Header Files** → Add → Existing Item, and add all the `.h` files.
3. Right-click **Source Files** → Add → Existing Item, and add all the `.cpp` files.
4. Copy all the `.txt` data files into the **project folder**, next to the `.cpp` files. Visual Studio uses this folder as the working directory when you press Run.
5. Build and run with Ctrl + F5.

To run from the command line instead:

```
g++ -std=c++11 -o warehouse *.cpp
./warehouse
```

Keep the `.txt` files in the folder you run the program from.

---

## 2. Files in this project

The code is split by module. Each data structure has a header (`.h`) with the declarations and a source file (`.cpp`) with the function bodies.

**Data structures and core logic**

| Header / Source | Contents |
|---|---|
| `Utils.h` / `Utils.cpp` | Text helpers and validated keyboard input (`readInt`, `readId`, ...) |
| `Graph.h` / `Graph.cpp` | Module 1: adjacency-list graph, BFS queue, BFS, Dijkstra, file loading |
| `RackList.h` / `RackList.cpp` | Rack registry (which rack sits at which location) |
| `Inventory.h` / `Inventory.cpp` | Module 2: AVL tree of products, rack lists, reservations |
| `Plan.h` / `Plan.cpp` | Picking plan structures (trips, stops, route legs) |
| `Orders.h` / `Orders.cpp` | Module 3: order linked list and the FCFS order queue |
| `Robots.h` / `Robots.cpp` | Module 4: `Robot` base class, `Picker`, `Carrier`, `HeavyDuty`, robot list |
| `Charging.h` / `Charging.cpp` | Module 7 structures: charging stations, slots, FIFO waiting queues |
| `UndoStack.h` / `UndoStack.cpp` | Module 8: operation history stack |

**System class (menus and cross-module logic)**

| File | Contents |
|---|---|
| `WarehouseSystem.h` | Declaration of the `WarehouseSystem` class that connects all modules |
| `WarehouseSystem.cpp` | Loading all files and the main menu |
| `LayoutMenu.cpp` | Module 1 menu |
| `InventoryMenu.cpp` | Module 2 menu |
| `OrderMenu.cpp` | Module 3 menu and order cancellation |
| `RobotMenu.cpp` | Module 4 menu and maintenance |
| `Planning.cpp` | Module 5: rack allocation, picking-plan heuristic, robot selection, reservation |
| `Execution.cpp` | Module 6: trip validation, execution, route recalculation, cancel assignment |
| `ChargingMenu.cpp` | Module 7: station choice, charging and the waiting queue |
| `UndoMenu.cpp` | Module 8: undo with consistency checks |
| `main.cpp` | Program entry point |

**Screenshots:** the `screenshots/` folder holds the program output shown in section 8.

**Data files**

| File | Format |
|---|---|
| `locations.txt` | Graph nodes: `ID TYPE NAME` |
| `pathways.txt` | Graph edges: `FROM TO DISTANCE STATUS` |
| `racks.txt` | Rack positions: `RACKID LOCATIONID` |
| `chargers.txt` | Charging stations: `STATIONID LOCATIONID SLOTS` |
| `products.txt` | Products: `ID NAME UNITWEIGHT REORDERLEVEL` |
| `inventory.txt` | Stock per rack: `PRODUCTID RACKID QUANTITY` |
| `robots.txt` | Robots: `ID TYPE LOCATION BATTERY CAPACITY` |
| `orders.txt` | Orders: `ORDERID CUSTOMERID PRODUCT QTY [PRODUCT QTY ...]` |

File rules:
- Values are separated by spaces. Names use `_` instead of spaces (for example `Phone_Case`), and the program shows them with spaces.
- Lines starting with `#` are comments and are skipped.
- A bad line is reported with its line number and skipped. The program does not crash.
- Nothing is hardcoded. All data comes from these files.

ID formats: Location `L01`, Rack `RK04`, Product `P101`, Robot `RB01`, Charging station `C01`, Order `O101`, Customer `CU12`. Manual robot tasks use `T01`.

---

## 3. Data structures used (all manual)

| Structure | Used for |
|---|---|
| Graph with adjacency list (dynamic array of locations, linked list of edges) | Warehouse layout |
| BFS (own integer queue) | Connectivity check |
| Dijkstra | Every shortest route |
| AVL tree | Product index (one node per product) |
| Singly linked lists | Rack entries per product, reservation records, orders, order items, robots, racks, stations, plan trips, stops, legs |
| Queue (linked list with front and rear pointers) | First-come, first-served pending order queue |
| Queue (linked list) | Waiting queue of each charging station |
| Stack (linked list) | Undo history |
| Inheritance | `Robot` base class with `Picker`, `Carrier` and `HeavyDuty` |

Memory is managed with `new` and `delete`, and every class that owns memory has a destructor. Valgrind reports **0 bytes in use at exit and 0 errors** on full test runs.

---

## 4. Menu map

**Main menu**
1. Warehouse Layout and Pathways
2. Product Inventory and Storage Racks
3. Customer Orders
4. Robot Fleet
5. Process Next Order (Robot Assignment and Picking Plan)
6. Order Picking and Delivery Execution
7. Robot Battery and Charging
8. Operation History and Undo

**Module 1:** display layout · add location · add pathway · remove pathway · block pathway · reopen pathway · search location · BFS connectivity · Dijkstra shortest route · display racks

**Module 2:** display products · insert · delete · search · add rack entry · update rack quantity · remove rack entry · racks of a product · total and available stock · low-stock report · AVL tree view

**Module 3:** display orders · add order · add products to a pending order · search · enqueue pending orders · display queue · peek and size · cancel order · remove cancelled orders from the queue · refresh statuses · completed and pending lists

**Module 4:** display all or available robots · register robot · search · update battery · assign to a picking task (T##) · release after task · maintenance on and off

**Module 5:** takes the oldest pending order and builds and compares a plan for every robot. It shows the chosen plan, asks for confirmation, reserves the stock and assigns the robot, then opens the execution screen.

**Module 6:** shows an order's plan and its execution screen. The screen has these options:
`1. Execute Trip  2. Recalculate Route  3. Cancel Assignment  4. Assign but not execute now`

**Module 7:** display stations · robots below 20% · find a station · check free slots · send to charging (starts charging or joins the queue) · start at a chosen station · complete charging · remove from a queue · update battery

**Module 8:** show the most recent operation · undo · discard the top entry · full history

---

## 5. Design decisions and tie-breaks (documented as required)

**Dijkstra tie-break**
- When two routes have equal distance, the route with fewer locations wins.
- If they are still tied, the route found first is kept. Dijkstra always expands the unvisited node with the smallest distance, then fewest hops, then the earlier position in `locations.txt`, so the result is always the same.
- BFS and Dijkstra both ignore BLOCKED pathways.

**Rack allocation (Module 2 rule)**
- The reference location is the robot's current location for every product in the order. This matches the worked example in the project document.
- Only racks with available stock above 0 and a reachable location are considered.
- If one or more racks can supply the whole remaining quantity, the nearest of them is chosen. Ties go to the larger available quantity, then the smaller RackID.
- Otherwise, all available stock is taken from the nearest rack (same tie-breaks), and the rule repeats for what is left.

**Picking plan (nearest-reachable-rack heuristic)**
1. Stock is allocated for every product using the rule above.
2. The visit order always goes next to the nearest rack that still has something to collect. Ties go to the smaller RackID. All products at one rack are collected in the same visit.
3. Stops are added in visiting order until the next unit would go over capacity. A stop can be split by whole units across trips. A full trip goes to the nearest packing station, and the next trip starts from there.
4. After the last pickup, the robot goes to the nearest packing station. Ties go to the smaller location ID.
5. Battery is worked out leg by leg: `distance × rate × (1 + 0.5 × carriedWeight / capacity)`.

**Robot selection**
- A robot is eligible when it is Available, passes its type rule, can carry the heaviest single unit, and has battery of at least the plan's consumption + 10.
- Among eligible robots: fewest trips, then smallest distance, then smallest RobotID.
- If no robot works, the reasons are listed: not available, eligibility, capacity, route, or battery. Battery problems come with a suggestion to charge.

**Orders and the queue**
- If an order has a shortage, it is reported and the user is asked whether to reserve only the available quantity. If the user says no, the order keeps its place and the next order is tried.
- Reservation is all-or-nothing. If any stop fails, everything reserved so far is rolled back.
- An order leaves the queue only after the plan is confirmed. Its status then goes Reserved → Assigned.
- After some deliveries but not all, the status is Partially Fulfilled. When every item is fully delivered, it is Completed. With a partial reservation, the order ends as Partially Fulfilled.
- Cancel Assignment releases only the stock not yet collected, frees the robot, and puts the order back at the front of the queue as Pending. Items already delivered stay delivered.

**Execution consistency**
- Before a trip, the program checks the robot, its start position, that every pathway on the route is OPEN, battery (trip + 10), capacity, and the reserved stock. Nothing changes until every check passes.
- Each stop has a `collected` flag, so stock is never deducted twice.
- Trips and deliveries are never put on the undo stack.

**Charging**
- The robot goes to the nearest reachable station with a free slot. If no station has one, it joins the queue of the nearest reachable station. Ties go to the smaller station ID.
- "Reachable" also means the robot has enough battery to drive there empty (`distance × rate`).
- If no station is reachable, the program offers to mark the robot Unavailable for manual handling.
- Completing a charge sets the battery to 100%, frees the slot and automatically starts the next robot in that station's FIFO queue.
- A robot that is not below 20% can still be charged after a confirmation.

**Undo**
- Three operations are recorded: manual rack quantity update, block pathway, and robot maintenance change.
- An undo that would break consistency is rejected and stays on the stack. This happens when the restored quantity is below the reserved quantity, when the rack entry is gone, or when the robot is now busy or charging. The top entry can be discarded from the menu.
- Undo of a block is never rejected. If the pathway was removed later, the program just reports that.

---

## 6. Sample dataset (meets the minimum requirements)

- **16 locations:** 3 packing stations (L01, L10, L12), 2 charging locations (L11, L13) and 11 rack locations. Pathway L03-L14 starts BLOCKED.
- **11 products.** Several are stored in more than one rack (P101 in 3 racks, P102, P103, P104, P106, P108 and P110 in 2 racks each).
- **11 racks** and **2 charging stations** (C01 with 1 slot, C02 with 2 slots).
- **5 valid robots:** 2 Pickers, 2 Carriers and 1 Heavy-duty. RB04 starts at 15% battery, so it needs charging. RB06 is a Picker with 25 kg capacity and is **rejected on purpose** to show capacity validation.
- **10 orders:**
  - O101 to O104 arrive in a known sequence to test first come, first served.
  - O105 (18.5 kg) shows the "single trip is preferred" rule.
  - O106 is a **stock shortage**: 8 monitors are ordered but only 5 are in stock.
  - O107 (66 kg) is **heavier than any robot can carry in one trip**. It is split into 3 trips.
  - O110 orders 18 × P101 and is allocated across several racks.

---

## 7. Suggested test walkthrough (for report screenshots)

1. **Module 1 → 9**, route L01 to L08. Then **5** to block L06-L08, and run **9** again to see a different route. Then **8** (BFS) from L01 to L16.
2. **Module 2 → 11** for the AVL tree, **8** with P101 for its rack list, and **10** for the low-stock report.
3. **Module 3 → 6** for the queue. Cancel O102 with **8**, then view the queue again.
4. **Main 5** processes O101. Pick 4 ("assign but not execute now").
5. **Module 1 → 5** blocks L01-L02. In **Module 6 → 2**, O101: Execute fails, so choose Recalculate Route, then Execute.
6. **Main 5** repeatedly: answer `n` at O106's shortage to see it skipped, and run O107 to see a 3-trip plan executed trip by trip.
7. **Module 7:** send RB04, then send other robots with `y` until C02's queue fills. Complete charging and watch the next robot in the queue start automatically.
8. **Module 2 → 6** to change a quantity, **Module 4 → 8** to put a robot in maintenance, then **Module 8 → 2** to undo each one. Try an undo after reserving stock to see a rejection.

---

## 8. Output screenshots

All screenshots were taken while running the program in Visual Studio with the sample data files.

### Module 1: Shortest route with Dijkstra
Route from L01 to L08: L01 → L02 → L04 → L06 → L08, total distance 18 units.

![Module 1 shortest route](screenshots/01_module1_shortest_route.jpg)

### Module 2: AVL tree and racks of a product
The product AVL tree is printed sideways with each node's height. P101 is stored in three racks (RK01, RK03, RK06), and the table shows total, reserved and available stock for each.

![Module 2 AVL tree and racks](screenshots/02_module2_avl_tree_and_racks.jpg)

### Module 3: Pending order queue (first come, first served)
Orders loaded from `orders.txt` are queued in file order, from O101 at the front to O110 at the rear. Queue size: 10.

![Module 3 order queue](screenshots/03_module3_order_queue.jpg)

### Module 4: Robot fleet
All five robots with their type, location, battery, capacity and status. RB04 is below 20% and is flagged as needing charging.

![Module 4 robot fleet](screenshots/04_module4_robot_fleet.jpg)

### Modules 5 and 6: Picking plan, robot selection and execution
For order O101, every robot is compared. RB03 (Heavy-duty) is not eligible for a light order. RB01 wins because it has the fewest trips and the shortest distance. The plan shows routes, weight and battery per leg. After confirmation the stock is reserved, the trip is executed, and the order becomes Completed.

![Modules 5 and 6 plan and execution](screenshots/05_module5_6_plan_and_execution.jpg)

### Module 7: Charging
RB04 (15% battery) is sent to charging. The nearest station with a free slot is C02 at L13, so RB04 starts charging there. The station display shows slots, the robots charging and the FIFO waiting queues.

![Module 7 charging](screenshots/06_module7_charging.jpg)

### Modules 1 and 8: Block a pathway, then undo
Pathway L06–L08 is blocked, and the operation is pushed onto the undo stack. In Module 8, Undo pops it and the pathway is OPEN again.

![Block and undo](screenshots/07_module1_8_block_and_undo.jpg)
