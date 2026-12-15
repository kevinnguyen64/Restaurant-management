# Restaurant Management System: Updated Demo

The program now uses customer names and phone numbers instead of customer IDs.

## Build and run

On Windows in VS Code:
```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant.exe
.\restaurant.exe
```

## Demo steps and what to type

1. Choose **1**, enter name **Alex**, phone **6195550101**.
2. Choose **1** again, enter **Taylor**, phone **6195550112**.
3. Choose **8** to show the waiting list, with Alex first and Taylor second.
4. Choose **2** to seat Alex automatically at table 1. No table number is needed.
5. Choose **2** again to seat Taylor automatically at table 2.
6. Choose **7** to show which tables are occupied or available.
7. Choose **3**, enter table **1**, then food **1** (Burger). Ticket **1001** is created.
8. Choose **4** to see the pending food ticket, then **9** for the next kitchen ticket.
9. Choose **6**, enter **6195550112** to find Taylor by phone.
10. Choose **5**, enter **1001** to complete Alex's ticket.
11. Choose **10**, enter table **1** to check out Alex. The table becomes available.
12. Choose **3**, enter table **2**, then food **2** (Pizza). Ticket **1002** is created.
13. Choose **10**, enter table **2**, and type **y** to cancel its pending ticket and clear the table.
14. Choose **4** and **7** to see the cancelled Pizza ticket and both tables available.
15. Choose **11** to see the menu sorted by its binary search tree, then **12**, food ID **2**, to find Pizza.
16. Choose **13**, area **1** (Entrance) and area **4** (Kitchen) to show BFS graph search.
17. Choose **14** to show tables ranked by unfinished tickets using insertion sort.
18. Choose **0** to exit.

The hash table searches customers by phone number, the queue handles waiting customers, the linked list handles tickets, the BST handles menu items, and the graph handles routes.
