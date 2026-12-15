# Restaurant Management System

**CS 210 Final Project**  
**Student: Truong Duy Nguyen**

## Introduction

My project is a restaurant management program written in C++. It helps front-of-house workers manage customers, tables, and food tickets without keeping everything on paper. The goal is to make the program simple enough for someone to use during a busy shift.

The updated version asks for a customer's name and phone number, not a customer ID. It also shows which customer is next and automatically seats them at the first free table.

## Program structure

The program runs in a terminal. The main menu connects the customer waiting list, the tables, and food tickets. It also includes features to search the menu, find customers, and find a route through the restaurant.

The five main data structures are:

- **Linked list:** Stores food tickets and keeps track of pending, completed, or cancelled status.
- **Queue:** Stores phone numbers in the order customers arrive, so the first customer is seated first.
- **Hash table:** Stores customer information and uses a phone number to find them.
- **Binary search tree:** Stores food items and displays the menu in order by food ID.
- **Graph:** Uses connected restaurant areas and breadth-first search to find a short path.

Insertion sort is also used to rank tables by the number of pending orders.

## How the program works

First, an employee chooses option 1 and enters a name and phone number. The phone number can include common formatting characters such as dashes. The program checks that it has 10 digits and does not already belong to a waiting or seated customer.

Next, choosing option 2 seats the next person at the first available table automatically. The main menu always shows the next waiting customer and how many tables are free.

Once a customer is seated, an employee can create a food ticket for that table. The program gives the ticket an automatic number, such as 1001, and stores it in a linked list. Workers can view tickets, mark them completed, or see the next pending kitchen ticket.

Option 10 checks out a table and makes it available again. If that table still has unfinished food tickets, the program asks for confirmation before cancelling those tickets. Completed tickets stay in the history, and cancelled tickets do not appear as pending kitchen work. Customer information is removed at checkout so the same phone number can be used on a later visit.

Employees can also search customers by phone, search menu items by food ID, see restaurant routes, and rank the busiest tables.

## Time and space complexity

Let C be the number of customers, T the number of tickets, M the number of menu items, V the number of areas, E the number of connections, and K the number of tables.

- Enqueue or dequeue a waiting customer: **O(1)** time.
- Find a customer by phone in the hash table: **O(1)** expected time, **O(C)** worst case because of collisions.
- Append a ticket: **O(1)** time.
- Find, complete, or cancel tickets: **O(T)** time.
- Search the binary search tree: **O(log M)** for a balanced tree and **O(M)** in the worst case.
- Breadth-first search: **O(V + E)** time and **O(V)** temporary space.
- Table sorting with insertion sort: **O(T + K²)** time.

Total stored information requires **O(C + T + M + V + E)** space.

## Example and testing

A representative sequence is:

```text
Customer name: Alex
Phone number (10 digits): 6195550101
Alex added to the waiting list.
NEXT CUSTOMER: Alex (619-555-0101)
Seated Alex at table 1.
Created ticket 1001 for table 1 (Burger).
Ticket 1001 marked completed.
Table 1 is now available.
```

Additional important cases are entering an invalid phone number, trying to register a duplicate phone, seating someone when every table is occupied, attempting to order from an empty table, and checking out a table with a pending ticket.

## Limitations and conclusion

The program does not save information when it closes. It includes five fixed tables, a small menu, and a simple restaurant map. It is a console application rather than a graphical point-of-sale system.

This project helped me learn how C++ data structures can support everyday restaurant tasks. I also learned that making the menu easier to use is important, not just making the code work.
