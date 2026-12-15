# CS 210 Final Presentation Script

**Student:** Truong Duy Nguyen  
**Project:** Restaurant Management System  
**Length:** About 3 minutes when spoken at a normal speed

## Slide 1: Introduction and Problem

Hello, my name is Truong Duy Nguyen. My CS 210 final project is a Restaurant Management System. The idea came from how restaurants have to manage customers, tables, and food tickets during a busy shift. Instead of writing everything down on paper, the staff can use one program to keep track of these tasks. My program is written in C plus plus seventeen and runs in the terminal. It is designed mainly for front-of-house workers such as hosts and servers.

## Slide 2: Solution and Architecture

The program has a simple numbered menu. Workers can add a customer, seat the next customer, create a food ticket, and mark a ticket as complete. They can also search for customers and food items. The main function handles the choices, and separate classes manage each type of information. For example, the customer class is connected to a waiting queue, while the order list keeps track of food tickets. The menu tree and restaurant graph handle searching and finding routes.

## Slide 3: Data Structures

I used five important data structures. First, a linked list stores food tickets because new tickets are created as customers order. Second, a queue keeps customers in the order they arrive, so the first person waiting gets seated first. Third, a hash table finds customers using their ID. Fourth, a binary search tree stores menu items and prints the items in sorted ID order. Fifth, a graph represents the restaurant areas. Breadth-first search finds a route with the fewest hallways. I also used insertion sort to rank tables by how many pending tickets they have.

## Slide 4: Complexity and Testing

The queue can add or remove the next customer in constant time. The hash table has constant average search time, although collisions can make the worst case slower. Finding a food ticket takes linear time because the program checks the list. The tree can search quickly on average, but it is not balanced. Breadth-first search takes time based on the number of areas and hallway connections. I compiled the project with C plus plus seventeen and ran automated checks. All twenty-three checks passed, including tests for duplicate IDs, invalid tables, customer searching, and the shortest route.

## Slide 5: Results and Improvements

The finished program can seat customers in arrival order, create and complete tickets, search for menu items, and find routes through the restaurant. It also shows which tables have the most unfinished orders. The main limitation is that the information is not saved when the program closes. A future version could save customer and order information, add payments, let workers edit the menu, and have a graphical interface. The project shows how the data structures from CS 210 can help organize real restaurant operations.

## Program demonstration

I will now demonstrate a run of the actual C plus plus program. The sample starts by adding Alex and Taylor as customers, and then seating them in order at two tables. It creates three food tickets and ranks the tables by pending orders. The kitchen ticket is completed, and table one is cleared. Finally, it searches for Taylor and for Pizza, and uses breadth-first search to find the route from the entrance to the kitchen. This demonstrates the main features working together in one application.

## Recording instructions

Open your five-slide PowerPoint, record your voice going through the slides, and show a terminal where you compile and run the program. You can follow the demo steps in `DEMO.md` or paste the contents of `tests/sample_input.txt` into a terminal run. Keep your video below five minutes. The supplied MP4 is a narrated example with captured actual test results, not a recording of you speaking.