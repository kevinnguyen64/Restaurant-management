# Restaurant Management System

**CS 210 Final Project**  
**Student:** Truong Duy Nguyen  
**Language:** C++17

## What my project does

My project is to make a program for restaurants to help with management. It helps front-of-house employees take orders, track food tickets, and manage tables without having to write everything down on paper. The program runs in a terminal and uses a numbered menu.

## Build and run in VS Code

1. Download or clone this project, and open the project folder in VS Code.
2. Open **Terminal > New Terminal**.
3. Make sure a C++ compiler such as g++ is installed.
4. Run these commands in the project folder.

**Windows PowerShell:**

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant.exe
.\restaurant.exe
```

**macOS or Linux:**

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant
./restaurant
```

You can also use `run.bat` (Windows) or `sh run.sh` (macOS/Linux).
There are no external dependencies. No `using namespace std;` is used.

## How to use it

Enter the number of an action in the program menu:

- **1** Add a customer by ID, name and party size.
- **2** Seat the first customer in the queue at an empty table.
- **3** Create a food ticket for an occupied table.
- **4 and 5** View and finish tickets.
- **6** Search customers by ID.
- **7 and 8** Show tables and waiting customers.
- **9 and 10** View the next kitchen ticket and clear a table after finishing tickets.
- **11 and 12** Display the sorted menu or find a food item by ID.
- **13** Find a path between two restaurant areas.
- **14** Rank tables by the number of pending tickets.
- **0** Exit.

**Example:** Choose 1 to add Alex (ID 101, party of 2), choose 2 to seat Alex at table 1, choose 3 to create a Burger ticket for that table, and choose 5 to finish the ticket.

## Where and why I used each data structure

| Data structure | Implementation in `main.cpp` | Why it helps |
| --- | --- | --- |
| Linked list | `OrderList` with `Node* head` and `Node* tail` | The number of food tickets changes. Tickets are appended, viewed, and marked completed. |
| Queue | `WaitingQueue` with front/back pointers | Customers are seated in the same order they arrive (FIFO). |
| Hash table | `CustomerHashTable`, 11 buckets with chaining, key `id % 11` | Finds a customer using their ID quickly on average. |
| Binary search tree | `MenuTree` with left/right child pointers | Finds food by ID and prints the menu sorted by ID using in-order traversal. |
| Graph | `RestaurantGraph`, six vertices and adjacency lists | BFS finds the shortest route in number of hallways between restaurant areas. |

## Searching and sorting

- **Searching:** hash lookup for customers, BST search for menu items, and BFS for restaurant paths.
- **Sorting:** in-order traversal lists menu items by ID; insertion sort ranks tables by how many food tickets are still pending. More pending orders means higher priority for the kitchen.

## Testing

The project is compiled using `-Wall -Wextra -Wpedantic` and tested using actual program input/output. Run the automated test script:

```bash
python3 tests/run_tests.py
```

The script rebuilds the program, replays two inputs, writes the actual outputs, and checks 23 behaviors. **All 23 checks passed** in the prepared version.

Or manually replay the example from a terminal:

```bash
./restaurant < tests/sample_input.txt
```

Windows Command Prompt: `restaurant.exe < tests\sample_input.txt`.

See `tests/test_results.txt` for exact check names and results, and `tests/sample_output.txt` and `tests/edge_cases_output.txt` for complete captured runs.

## Time and space complexity

Let **C** = customers, **T** = tickets, **M** = menu items, **V** = areas, **E** = hallway connections, and **K** = tables (K = 5).

- Queue add/seat: O(1) time, O(C) memory for waiting customers.
- Hash search/add: O(1) expected, O(C) worst-case time due to collisions.
- Linked-list ticket add: O(1); find/finish ticket: O(T).
- BST search: O(log M) for a balanced tree, O(M) worst case (this tree is not self-balancing); in-order display: O(M).
- BFS: O(V + E) time, O(V) temporary memory.
- Ranking tables: O(T + K²) time, O(K) temporary memory, using insertion sort.

## Known limitations

- Data is stored in memory and resets when the application closes.
- Only five tables and six fixed restaurant areas are included.
- Each table seats at most four customers, but the program does not track individual seats.
- The menu has four fixed foods, and each ticket has one food item.
- IDs cannot be reused during the same run.
- This is a console program, not a graphical POS system.
- The BST is not automatically balanced and hash performance depends on collisions.

## Repository files

- `main.cpp`: all source code, including the five custom data structures, BFS, and insertion sort.
- `README.md`: project instructions and explanation.
- `tests/run_tests.py`: test runner.
- `tests/sample_input.txt`, `tests/sample_output.txt`: normal workflow.
- `tests/edge_cases_input.txt`, `tests/edge_cases_output.txt`: invalid inputs and edge cases.
- `tests/test_results.txt`: 23 individual test checks.
- `run.bat`, `run.sh`: build-and-run helpers.
- `REPORT.md`: readable version of the five-page technical report. The formatted PDF is provided separately for Canvas.
- `PRESENTATION.md`: readable five-slide presentation content. The formatted PowerPoint/PDF files are provided separately for Canvas.
- `VIDEO_SCRIPT.md`: script for a personal live demo video. The narrated example MP4 is provided separately in the downloadable package.
- `VIDEO_SCRIPT.md`: spoken script to use if recording a personal presentation.
- `CANVAS_DISCUSSION_POST.md`: post draft and source code for the Canvas discussion.

## GitHub version

Use the link to the repository containing your submitted code and the full commit SHA, shown using `git rev-parse HEAD`. The repository link and SHA must both be included in your Canvas post. Uploading the files alone does not submit the Canvas discussion.

## GitHub repository

Target repository: https://github.com/kevinnguyen64/Restaurant-management

The C++ code and text documentation are published here. The formatted PDF report, PowerPoint and recorded example video are provided separately in the class submission package. Obtain the exact final commit SHA from the repository for the Canvas post.