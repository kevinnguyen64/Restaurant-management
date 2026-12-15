# Restaurant Management System

**CS 210 Final Project**  
**Truong Duy Nguyen**

## 1. Introduction and problem

My project is a C++ restaurant management program for front-of-house workers. Restaurants need to keep track of which customers are waiting, which tables are occupied, and which food orders still need to be paid. I designed the program around a normal restaurant workflow instead of many unrelated menu actions.

The main workflow is: add a customer to the waitlist, assign that customer to a table, place food orders for the table, view the tickets, and pay/close the table when finished. When the bill is confirmed as paid, the table becomes available again.

## 2. Architecture and implementation

The entire program is implemented in `main.cpp` and runs in a terminal. It asks for a customer's name and 10-digit phone number. The phone number is an internal lookup key, so staff never need a separate customer ID.

Option 1 adds a person to the waiting list. Option 2 shows the waiting list and lets staff select a customer and an available table. Option 3 opens a table menu for ordering food, viewing its unpaid tickets, or completing payment. Option 4 lists tickets from all tables, including paid history. Option 5 displays the food menu. Option 6 contains the graph and sorting features required by the class.

Food items have fixed example prices. The program adds the prices of the table's unpaid tickets to show the amount due. Selecting Pay and confirming the transaction marks every open ticket on that table paid, removes the customer from the active customer table, and frees the table for reuse. The program does not process real payments.

## 3. Data structures and algorithms

**Linked list:** Each food item creates a ticket node. Nodes store an order number, table number, customer name, food name, price, and paid status. Adding a ticket to the end takes constant time.

**Queue:** Customers are added in arrival order. The waiting list is printed in that order. Staff can choose a numbered customer from the list and assign them to a table; removing someone from a particular position takes linear time.

**Hash table:** Active customer records are indexed by phone number. Separate chaining handles collisions and allows fast average lookup. After checkout the record is removed so the phone number can be reused on a later visit.

**Binary search tree:** Menu items are stored by numeric food ID. In-order traversal displays Burger, Pizza, Salad, and Pasta in ID order. Search finds the selected item's name and price.

**Graph and BFS:** Six restaurant areas are connected by hallways. Breadth-first search finds a route using the fewest hallways.

**Insertion sort:** Tables can be ranked by the number of unpaid food tickets, placing the busiest tables first.

## 4. Complexity

Let C = active customers, T = tickets, M = menu items, V = restaurant areas, E = hallway connections, and K = tables (five total).

| Operation | Time |
| --- | --- |
| Add customer to waiting queue | O(1) |
| Select and remove waiting customer | O(C) |
| Hash-table customer lookup | O(1) expected; O(C) worst |
| Append ticket to linked list | O(1) |
| View tickets, find table total, pay tickets | O(T) |
| Search binary search tree | O(log M) balanced; O(M) worst |
| Graph BFS | O(V + E) |
| Sort table workload | O(T + K²) |

Total stored space is O(C + T + M + V + E). Queue nodes, hash nodes, ticket nodes, tree nodes, and graph edges all have their own memory.

## 5. Results and conclusion

The C++17 program compiles with `g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant`, without warnings. I exercised the complete customer flow locally, including two customers, assigning separate tables, creating Burger and Pizza orders, viewing the $26.00 total, confirming payment, seeing paid ticket history, and reusing the cleared table. I also checked cancelling a payment confirmation, graph routing, and the table-sorting menu.

An example checkout message is:

```text
Payment recorded for Alex Smith: $26.00 (2 ticket(s)).
Table 1 is now AVAILABLE.
```

The main limitation is that all data disappears when the program closes. The menu and number of tables are fixed, and the payment step only records a simulated payment. A future version could store data in a file, handle more tables and menus, or use a graphical interface.

This project helped me understand how linked lists, queues, hash tables, trees, graphs, and sorting algorithms fit together in a useful C++ program.
