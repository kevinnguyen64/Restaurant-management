# Restaurant Management System
## Final Technical Report, Truong Duy Nguyen, CS 210

### Page 1: Introduction
My project is to make a C++ program for restaurants to help with management. The goal is to make it easier for front-of-house employees to take orders, track tickets, and keep track of tables instead of writing everything down. The program is designed for hosts and servers.

**Problem statement:** During a busy shift, handwritten notes can be difficult to organize. Customers wait for tables, servers take orders, and the kitchen needs to know which tickets are unfinished. A small restaurant can benefit from one simple program for these tasks.

**Objectives:** Keep a waiting list in arrival order; search customers by ID; create, display, and finish tickets; search and sort food menu; find routes between restaurant areas and rank tables by pending tickets.

**Input/output:** Front-of-house staff enter menu choices, customer IDs, names, party sizes, table numbers, food IDs, and ticket IDs. The program displays waiting lists, table statuses, tickets, customer information, menu items, and routes.

**Scope:** A terminal-based C++17 program with five tables, four menu items and six restaurant areas.

### Page 2: System Architecture
The numbered terminal menu in `main.cpp` calls classes that manage the customer hash table and waiting queue, linked-list food tickets, binary search tree for the menu, and graph of restaurant areas.

```text
              Terminal Menu (main)
                      |
           +----------+----------+
           |          |          |
        Customers   Tickets    Menu/Map
        Hash/Queue    List      BST/Graph
```

**Example flow:** Add Alex (ID 101, party of 2) to the hash table and waiting queue. Seat Alex at table 1. Order Burger by searching the menu tree and creating a linked-list ticket. Complete ticket 1001. Clear table after no orders remain pending. The program also searches customers, finds routes with BFS, and sorts tables by workload.

Each data structure has its own class and uses nodes or adjacency lists. Invalid IDs and unavailable tables are checked before changes.

### Page 3: Data Structures and Algorithms
- **Linked list (OrderList):** Stores food ticket nodes connected by next pointers. Appending takes O(1) and ticket lookup takes O(T).
- **Queue (WaitingQueue):** FIFO sequence of customer IDs, with front/back pointers. Seating is in arrival order.
- **Hash table (CustomerHashTable):** Uses `id % 11` and chained buckets for quick average customer lookup.
- **Binary search tree (MenuTree):** Finds menu items by ID and lists them in ID order through in-order traversal.
- **Graph (RestaurantGraph):** Six restaurant areas and adjacency lists. BFS finds paths with the fewest hallways.
- **Insertion sort:** Ranks tables from most to fewest pending food tickets.

Examples: Food item 2 is Pizza; shortest route may be Entrance -> Register -> Dining Area -> Kitchen; pending ticket counts may be Table 1 = 2, Table 2 = 1.

### Page 4: Time and Space Complexity
Let C = customers, T = tickets, M = menu items, V = areas, E = hallways, K = tables (K = 5).

| Operation | Time | Extra space |
| --- | --- | --- |
| Queue add / seat | O(1) | O(1) |
| Customer hash lookup | O(1) average; O(C) worst | O(1) |
| Append ticket | O(1) | O(1) per ticket |
| Find / complete ticket | O(T) | O(1) |
| BST lookup | O(log M) average; O(M) worst | O(1) iterative |
| In-order menu printing | O(M) | O(h) call stack |
| Graph BFS | O(V + E) | O(V) |
| Rank tables | O(T + K^2) | O(K) |

Overall stored data uses O(C + T + M + V + E) space. Hash collisions can slow down lookups; the BST is not balanced, so worst-case searches can be linear. BFS works because each hallway has equal cost. Insertion sort is reasonable for only five tables.

### Page 5: Testing, Results, and Conclusion
The project compiles with `g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant`. Running `python3 tests/run_tests.py` confirms **23/23 checks passed**, with no compiler warnings.

Representative output:
```text
Seated Alex at table 1.
Created ticket 1001 for table 1.
Next kitchen ticket: 1001, Table 1, Burger
Ticket 1001 marked completed.
Route: Entrance -> Register -> Dining Area -> Kitchen
Hallways used: 3
```

The program handles duplicate customer IDs, out-of-range party sizes, orders for empty tables, occupied tables, unknown tickets, invalid menu items, and invalid areas.

**Limitations:** Information is stored only while running. The project uses a small fixed menu, five tables, and a fixed restaurant map. Future improvements could save data, track payments, edit menu items, and add a GUI.

**Conclusion:** This project applies CS 210 data structures to a practical restaurant workflow, with working customer and ticket management, searching, sorting, and graph traversal.

*The original formatted five-page PDF is included in the separately provided submission ZIP.*
