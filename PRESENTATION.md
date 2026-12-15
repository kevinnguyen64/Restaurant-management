# Restaurant Management System, five-slide presentation
**CS 210 | Truong Duy Nguyen**

## Slide 1. Project title, introduction and problem
**Restaurant Management System**
A simple C++ program for front-of-house staff.

Problem: Handwritten orders, waiting lists, and table notes can be hard to track during a busy shift.

Goal: Manage customers, tables, and food tickets in one console program.

## Slide 2. Solution and architecture
Staff selects options in the terminal menu.

| Customers | Tables and tickets | Menu and routes |
| --- | --- | --- |
| Hash table and waiting queue | Five tables and linked list | Search tree and graph |

Flow: Add customer -> Seat table -> Create ticket -> Complete ticket.

## Slide 3. Data structures and algorithms
- Linked list: stores food tickets.
- Queue: seats customers FIFO.
- Hash table: finds customers by ID.
- Binary search tree: finds and sorts menu items.
- Graph and BFS: finds routes between areas.
- Insertion sort: ranks tables by unfinished orders.

## Slide 4. Implementation, complexity and testing
- C++17, terminal menu, custom classes and pointer-based nodes.
- Queue: O(1).
- Ticket search: O(T).
- BFS route search: O(V + E).
- Insertion sort: O(K²) when ranking K = 5 tables.
- **23/23 tests passed**, including invalid tables, duplicate IDs, unknown tickets, and sorting.

## Slide 5. Results, conclusion and future improvements
Working results: Seats customers in order, tracks pending tickets, searches customers and menu items, and finds restaurant routes.

Future improvements: Save data to files, edit food and table details, track payments, and add a graphical interface.

Conclusion: Data structures can make everyday restaurant tasks easier to organize.

*The original five-slide presentation is also available as PDF and PowerPoint in the submission package.*
