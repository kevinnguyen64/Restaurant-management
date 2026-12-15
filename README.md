# Restaurant Management System

**CS 210 Final Project**  
**Student:** Truong Duy Nguyen  
**Language:** C++17

## Project overview

This program helps front-of-house restaurant staff manage a waiting list, seat customers, enter food orders, review tickets, and check out tables. Customers are identified by their name and phone number. Staff do not need to create or remember customer IDs.

## How it works

**Waitlist → Table → Food order → Ticket → Payment → Available table**

1. Choose **1** to add a customer's name and phone number to the waitlist.
2. Choose **2** to see the waitlist. Select a customer by their position in the list and assign them to an available table. You can seat anyone in the list. They are removed from the waitlist once seated.
3. Choose **3** to see all five tables. Pick an occupied table to open its menu:
   - **1:** Order food, selecting as many menu items as needed.
   - **2:** View unpaid tickets for this table and the amount due.
   - **3:** Complete/pay the bill. After confirming, the program marks all that table's tickets paid, checks out the customer, and makes the table available for the next customer.
4. Choose **4** to view all tickets, including previously paid ones.
5. Choose **5** to show the food menu.
6. Choose **6** for the course's graph-route and insertion-sort features.
7. Choose **0** to exit.

**Important:** The payment option is a demonstration of checkout, not an actual credit card transaction.

## Compile and run

Open `main.cpp` in VS Code, then open the terminal.

**Windows PowerShell:**

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant.exe
.\restaurant.exe
```

**macOS/Linux:**

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant
./restaurant
```

The project uses only the C++ standard library and does not use `using namespace std;`.

## Example

1. Add **Alex Smith**, phone **6195550101**, through option 1.
2. Choose 2, pick customer **1**, and assign table **1**.
3. Choose 3, pick table **1**, then choose **1** to order food.
4. Add **Burger** (menu option 1, $12.00) and **Pizza** (menu option 2, $14.00), then enter **0** to finish ordering.
5. In the table menu, choose **2** to view tickets. The total is **$26.00**.
6. Choose **3** and confirm **y** to mark the tickets paid. Table 1 becomes available.
7. Choose 4 from the main menu to see the paid tickets in the history.

## Data structures

| Structure | Use |
| --- | --- |
| Linked list | Stores food tickets and their paid/unpaid status. |
| Queue | Stores waiting customers in arrival order. Seating removes the selected customer from the queue. |
| Hash table | Finds active customers by phone number, using separate chaining. |
| Binary search tree | Stores the menu and displays food items in ID order. |
| Graph | Stores six restaurant areas and uses BFS to find a short route between them. |
| Insertion sort | Ranks tables by the number of unpaid food tickets. |

Let C be active customers, T be tickets, M be menu items, V be restaurant areas, E be connections, and K be tables (K = 5). Hash lookup is O(1) expected, O(C) worst. Queue append is O(1), while selecting/removing a particular waiting customer is O(C). Adding a ticket is O(1). Finding or paying tickets is O(T). Tree search is O(log M) when balanced and O(M) worst. BFS is O(V + E), and table ranking is O(T + K²).

## Limitations

- Information is only stored in memory while the program is running.
- There are five fixed tables, four food items with example prices, and six restaurant areas.
- Customers provide a name and a 10-digit phone number; no party size is collected in this version.
- Selecting **Pay** marks tickets as paid and clears the table, but does not process a real payment.
- One food item creates one ticket. Paid tickets remain visible as history, even after the table is reused.

## Repository files

- `main.cpp`: Complete source code.
- `README.md`: Instructions and project explanation.
- `REPORT.md`: Technical report text.
- `DEMO.md`: Video demonstration walkthrough.
