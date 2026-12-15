# CS 210 Final Project Discussion Post

**Truong Duy Nguyen**  
**Project:** Restaurant Management System  
**Language:** C++17

## Final project

My project is a restaurant management program for front-of-house workers. It helps track customers waiting for a table, the tables that are occupied, and food tickets. It also lets staff search for customers and menu items and find routes between restaurant areas. The program runs in the terminal.

## GitHub repository and submitted version

Repository: https://github.com/kevinnguyen64/Restaurant_management-  
**Submitted commit SHA:** [ADD THE REAL SHA AFTER PUSHING THE FINAL FILES]

## Attachments

- Five-page technical report: `Nguyen_TruongDuy_FinalReport.pdf`
- Five-slide presentation: `Restaurant_Management_Presentation.pdf` or `.pptx`
- Video presentation: `Restaurant_Management_Demo.mp4` (machine-narrated example showing actual recorded C++ test output; if required to show your own live demo, replace with your own recording)

## Design and data structures

- **Linked list:** Keeps tickets so new tickets can be added and older ones marked finished.
- **Queue:** Keeps arriving customers in first-in, first-out order.
- **Hash table:** Stores customers by ID for average constant-time lookup.
- **Binary search tree:** Finds menu items by ID. In-order traversal shows the food menu sorted by ID.
- **Graph:** Represents restaurant rooms and hallways. BFS finds a route with the fewest hallways.
- **Insertion sort:** Sorts five tables by how many unfinished tickets they have.

## Testing and results

The program compiled using `g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant`. The automated test runner passed **23/23 checks**, including adding and seating customers, creating and completing tickets, hash and tree searches, BFS routing, insertion sort, and invalid-input cases.

Example output:

```text
Seated Alex at table 1.
Created ticket 1001 for table 1.
Next kitchen ticket: 1001, Table 1, Burger
Ticket 1001 marked completed.
Route: Entrance -> Register -> Dining Area -> Kitchen
Hallways used: 3
```

## Complexity

Adding or removing a customer from the queue is O(1). Hash-table lookups are O(1) on average and O(C) in the worst case due to collisions, where C is the number of customers. Adding a ticket is O(1), but finding or completing one is O(T) for T tickets. BST search is O(log M) on average and O(M) in the worst case for M menu items. BFS is O(V + E) for V areas and E hallway edges. Ranking the tables takes O(T + K²) for K tables, because the program counts pending tickets and then uses insertion sort.

## Source code

Complete course-relevant source code from `main.cpp`:

```cpp
#include <iostream>
#include <limits>
#include <string>

// CS 210 Final Project: Restaurant Management System
// Truong Duy Nguyen

struct Customer {
    int id;
    std::string name;
    int partySize;
};

// Hash table: stores customers so we can find them by ID.
class CustomerHashTable {
private:
    static const int SIZE = 11;

    struct Node {
        Customer customer;
        Node* next;
    };

    Node* buckets[SIZE];

    int hash(int id) const {
        return id % SIZE;
    }

public:
    CustomerHashTable() {
        for (int i = 0; i < SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    ~CustomerHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    Customer* find(int id) {
        if (id <= 0) return nullptr;
        Node* current = buckets[hash(id)];
        while (current != nullptr) {
            if (current->customer.id == id) {
                return &current->customer;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool add(int id, const std::string& name, int partySize) {
        if (id <= 0 || name.empty() || partySize < 1 || partySize > 4 || find(id) != nullptr) {
            return false;
        }
        int index = hash(id);
        Node* newNode = new Node{{id, name, partySize}, buckets[index]};
        buckets[index] = newNode;
        return true;
    }
};

// Queue: customers wait in the order they arrive (FIFO).
class WaitingQueue {
private:
    struct Node {
        int customerId;
        Node* next;
    };

    Node* frontNode;
    Node* backNode;

public:
    WaitingQueue() : frontNode(nullptr), backNode(nullptr) {}

    ~WaitingQueue() {
        while (!empty()) pop();
    }

    bool empty() const {
        return frontNode == nullptr;
    }

    void push(int customerId) {
        Node* newNode = new Node{customerId, nullptr};
        if (empty()) {
            frontNode = newNode;
        } else {
            backNode->next = newNode;
        }
        backNode = newNode;
    }

    int front() const {
        return empty() ? -1 : frontNode->customerId;
    }

    void pop() {
        if (empty()) return;
        Node* oldFront = frontNode;
        frontNode = frontNode->next;
        delete oldFront;
        if (frontNode == nullptr) backNode = nullptr;
    }

    void print(CustomerHashTable& customers) const {
        if (empty()) {
            std::cout << "Waiting list is empty.\n";
            return;
        }
        std::cout << "Waiting list (in order):\n";
        Node* current = frontNode;
        while (current != nullptr) {
            Customer* customer = customers.find(current->customerId);
            if (customer != nullptr) {
                std::cout << "ID " << customer->id << ": " << customer->name
                          << " (party of " << customer->partySize << ")\n";
            }
            current = current->next;
        }
    }
};

struct Order {
    int ticketId;
    int tableNumber;
    std::string food;
    bool completed;
};

// Linked list: stores food tickets and updates them when an order is done.
class OrderList {
private:
    struct Node {
        Order order;
        Node* next;
    };

    Node* head;
    Node* tail;
    int nextTicketId;

public:
    OrderList() : head(nullptr), tail(nullptr), nextTicketId(1001) {}

    ~OrderList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    int add(int tableNumber, const std::string& food) {
        int id = nextTicketId++;
        Node* newNode = new Node{{id, tableNumber, food, false}, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
        return id;
    }

    bool complete(int ticketId) {
        Node* current = head;
        while (current != nullptr) {
            if (current->order.ticketId == ticketId) {
                if (current->order.completed) return false;
                current->order.completed = true;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool hasPendingForTable(int tableNumber) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->order.tableNumber == tableNumber && !current->order.completed) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void print() const {
        if (head == nullptr) {
            std::cout << "No tickets yet.\n";
            return;
        }
        std::cout << "All food tickets:\n";
        Node* current = head;
        while (current != nullptr) {
            const Order& order = current->order;
            std::cout << "Ticket " << order.ticketId << ", Table " << order.tableNumber
                      << ", " << order.food << ", "
                      << (order.completed ? "Completed" : "Pending") << "\n";
            current = current->next;
        }
    }

    // Count unfinished tickets for each table. Used for the sorting feature.
    void countPending(int counts[], int tableCount) const {
        for (int i = 0; i < tableCount; i++) counts[i] = 0;
        Node* current = head;
        while (current != nullptr) {
            const Order& order = current->order;
            if (!order.completed && order.tableNumber >= 1 &&
                order.tableNumber <= tableCount) {
                counts[order.tableNumber - 1]++;
            }
            current = current->next;
        }
    }

    void showNext() const {
        Node* current = head;
        while (current != nullptr) {
            if (!current->order.completed) {
                std::cout << "Next kitchen ticket: " << current->order.ticketId
                          << ", Table " << current->order.tableNumber
                          << ", " << current->order.food << "\n";
                return;
            }
            current = current->next;
        }
        std::cout << "No pending tickets.\n";
    }
};

struct FoodItem {
    int id;
    std::string name;
};

// Binary search tree: organizes menu items by food ID.
class MenuTree {
private:
    struct Node {
        FoodItem food;
        Node* left;
        Node* right;
    };

    Node* root;

    Node* insert(Node* current, int id, const std::string& name) {
        if (current == nullptr) {
            return new Node{{id, name}, nullptr, nullptr};
        }
        if (id < current->food.id) {
            current->left = insert(current->left, id, name);
        } else if (id > current->food.id) {
            current->right = insert(current->right, id, name);
        }
        return current;
    }

    const FoodItem* find(Node* current, int id) const {
        while (current != nullptr) {
            if (id == current->food.id) return &current->food;
            if (id < current->food.id) current = current->left;
            else current = current->right;
        }
        return nullptr;
    }

    void printInOrder(Node* current) const {
        if (current == nullptr) return;
        printInOrder(current->left);
        std::cout << current->food.id << ". " << current->food.name << "\n";
        printInOrder(current->right);
    }

    void clear(Node* current) {
        if (current == nullptr) return;
        clear(current->left);
        clear(current->right);
        delete current;
    }

public:
    MenuTree() : root(nullptr) {
        // Add the items in mixed order to make a binary search tree.
        root = insert(root, 3, "Salad");
        root = insert(root, 1, "Burger");
        root = insert(root, 4, "Pasta");
        root = insert(root, 2, "Pizza");
    }

    ~MenuTree() {
        clear(root);
    }

    const FoodItem* find(int id) const {
        return find(root, id);
    }

    void print() const {
        std::cout << "Food menu (sorted by ID):\n";
        printInOrder(root);
    }
};

// Graph: restaurant areas are vertices and hallways are edges.
// An adjacency list stores the connections, and BFS finds a short route.
class RestaurantGraph {
private:
    static const int SIZE = 6;
    struct Edge {
        int to;
        Edge* next;
    };

    Edge* neighbors[SIZE];
    const std::string names[SIZE] = {
        "Entrance", "Waiting Area", "Dining Area",
        "Kitchen", "Storage", "Register"
    };

    void addOneWay(int from, int to) {
        Edge* edge = new Edge{to, neighbors[from]};
        neighbors[from] = edge;
    }

    void connect(int a, int b) {
        addOneWay(a, b);
        addOneWay(b, a);
    }

public:
    RestaurantGraph() {
        for (int i = 0; i < SIZE; i++) neighbors[i] = nullptr;
        connect(0, 1);  // Entrance - Waiting Area
        connect(1, 2);  // Waiting Area - Dining Area
        connect(2, 3);  // Dining Area - Kitchen
        connect(3, 4);  // Kitchen - Storage
        connect(2, 5);  // Dining Area - Register
        connect(5, 0);  // Register - Entrance
    }

    ~RestaurantGraph() {
        for (int i = 0; i < SIZE; i++) {
            Edge* current = neighbors[i];
            while (current != nullptr) {
                Edge* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    void showAreas() const {
        std::cout << "Restaurant areas:\n";
        for (int i = 0; i < SIZE; i++) {
            std::cout << i + 1 << ". " << names[i] << "\n";
        }
    }

    void findRoute(int start, int finish) const {
        if (start < 1 || start > SIZE || finish < 1 || finish > SIZE) {
            std::cout << "Invalid area number.\n";
            return;
        }
        start--;
        finish--;

        bool visited[SIZE] = {false};
        int previous[SIZE];
        int queue[SIZE];
        int front = 0;
        int back = 0;
        for (int i = 0; i < SIZE; i++) previous[i] = -1;

        // BFS visits nearby areas first, so the route has the fewest hallways.
        queue[back++] = start;
        visited[start] = true;
        while (front < back) {
            int current = queue[front++];
            if (current == finish) break;
            Edge* edge = neighbors[current];
            while (edge != nullptr) {
                if (!visited[edge->to]) {
                    visited[edge->to] = true;
                    previous[edge->to] = current;
                    queue[back++] = edge->to;
                }
                edge = edge->next;
            }
        }

        if (!visited[finish]) {
            std::cout << "No route found.\n";
            return;
        }

        int path[SIZE];
        int count = 0;
        for (int at = finish; at != -1; at = previous[at]) {
            path[count++] = at;
        }
        std::cout << "Route: ";
        for (int i = count - 1; i >= 0; i--) {
            std::cout << names[path[i]];
            if (i > 0) std::cout << " -> ";
        }
        std::cout << "\nHallways used: " << count - 1 << "\n";
    }
};

int readNumber(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) return -1;
        std::cout << "Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void showTables(const int tables[], CustomerHashTable& customers) {
    std::cout << "Tables:\n";
    for (int i = 0; i < 5; i++) {
        if (tables[i] == 0) {
            std::cout << "Table " << i + 1 << ": Available\n";
        } else {
            Customer* customer = customers.find(tables[i]);
            std::cout << "Table " << i + 1 << ": Occupied by "
                      << (customer == nullptr ? "Unknown" : customer->name) << "\n";
        }
    }
}

// Insertion sort ranks tables by the number of unfinished orders.
// If two tables have the same count, the smaller table number comes first.
void showBusyTables(const OrderList& orders) {
    const int TABLE_COUNT = 5;
    int counts[TABLE_COUNT];
    orders.countPending(counts, TABLE_COUNT);
    int ranked[TABLE_COUNT] = {1, 2, 3, 4, 5};
    for (int i = 1; i < TABLE_COUNT; i++) {
        int currentTable = ranked[i];
        int j = i - 1;
        while (j >= 0 && counts[ranked[j] - 1] < counts[currentTable - 1]) {
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = currentTable;
    }
    std::cout << "Tables sorted by pending orders (most first):\n";
    for (int i = 0; i < TABLE_COUNT; i++) {
        int table = ranked[i];
        std::cout << "Table " << table << ": "
                  << counts[table - 1] << " pending ticket(s)\n";
    }
}

void showMainMenu() {
    std::cout << "\n=== Restaurant Management System ===\n";
    std::cout << "1. Add customer to waiting list\n";
    std::cout << "2. Seat next customer\n";
    std::cout << "3. Create food order\n";
    std::cout << "4. View food tickets\n";
    std::cout << "5. Complete a ticket\n";
    std::cout << "6. Search for customer\n";
    std::cout << "7. Show tables\n";
    std::cout << "8. Show waiting list\n";
    std::cout << "9. Show next kitchen ticket\n";
    std::cout << "10. Clear a table\n";
    std::cout << "11. Show food menu (tree)\n";
    std::cout << "12. Find food item (tree)\n";
    std::cout << "13. Find route between areas (graph)\n";
    std::cout << "14. Show busiest tables (insertion sort)\n";
    std::cout << "0. Exit\n";
}

int main() {
    CustomerHashTable customers;
    WaitingQueue waiting;
    OrderList orders;
    MenuTree menu;
    RestaurantGraph graph;
    int tables[5] = {0, 0, 0, 0, 0}; // Each table holds up to four people.

    while (true) {
        showMainMenu();
        int choice = readNumber("Choose an option: ");
        if (choice == 0 || (choice == -1 && std::cin.eof())) {
            std::cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            int id = readNumber("Customer ID: ");
            std::string name;
            std::cout << "Customer name: ";
            std::getline(std::cin, name);
            int partySize = readNumber("Party size (1-4): ");
            if (customers.add(id, name, partySize)) {
                waiting.push(id);
                std::cout << "Customer added to waiting list.\n";
            } else {
                std::cout << "Could not add customer. Check ID, name, party size, or duplicate ID.\n";
            }
        } else if (choice == 2) {
            if (waiting.empty()) {
                std::cout << "No customers are waiting.\n";
                continue;
            }
            showTables(tables, customers);
            int table = readNumber("Choose a table (1-5): ");
            if (table < 1 || table > 5 || tables[table - 1] != 0) {
                std::cout << "Table is not available.\n";
            } else {
                int id = waiting.front();
                tables[table - 1] = id;
                waiting.pop();
                Customer* customer = customers.find(id);
                std::cout << "Seated " << customer->name << " at table " << table << ".\n";
            }
        } else if (choice == 3) {
            int table = readNumber("Table number (1-5): ");
            if (table < 1 || table > 5 || tables[table - 1] == 0) {
                std::cout << "Cannot order. Table is not occupied.\n";
                continue;
            }
            menu.print();
            int foodId = readNumber("Food item number: ");
            const FoodItem* food = menu.find(foodId);
            if (food == nullptr) {
                std::cout << "Invalid food item.\n";
            } else {
                int ticketId = orders.add(table, food->name);
                std::cout << "Created ticket " << ticketId << " for table " << table << ".\n";
            }
        } else if (choice == 4) {
            orders.print();
        } else if (choice == 5) {
            int ticketId = readNumber("Ticket ID to complete: ");
            if (orders.complete(ticketId)) {
                std::cout << "Ticket " << ticketId << " marked completed.\n";
            } else {
                std::cout << "Ticket not found or already completed.\n";
            }
        } else if (choice == 6) {
            int id = readNumber("Customer ID to search: ");
            Customer* customer = customers.find(id);
            if (customer == nullptr) {
                std::cout << "Customer not found.\n";
            } else {
                std::cout << "Customer: " << customer->name << ", ID " << customer->id
                          << ", Party size " << customer->partySize << "\n";
            }
        } else if (choice == 7) {
            showTables(tables, customers);
        } else if (choice == 8) {
            waiting.print(customers);
        } else if (choice == 9) {
            orders.showNext();
        } else if (choice == 10) {
            int table = readNumber("Table number to clear (1-5): ");
            if (table < 1 || table > 5 || tables[table - 1] == 0) {
                std::cout << "Table is already empty or invalid.\n";
            } else if (orders.hasPendingForTable(table)) {
                std::cout << "Finish the pending tickets before clearing this table.\n";
            } else {
                tables[table - 1] = 0;
                std::cout << "Table " << table << " is now available.\n";
            }
        } else if (choice == 11) {
            menu.print();
        } else if (choice == 12) {
            int foodId = readNumber("Food item ID to search: ");
            const FoodItem* food = menu.find(foodId);
            if (food == nullptr) {
                std::cout << "Food item not found.\n";
            } else {
                std::cout << "Found: " << food->id << ". " << food->name << "\n";
            }
        } else if (choice == 13) {
            graph.showAreas();
            int start = readNumber("Start area number: ");
            int finish = readNumber("Destination area number: ");
            graph.findRoute(start, finish);
        } else if (choice == 14) {
            showBusyTables(orders);
        } else {
            std::cout << "Invalid option.\n";
        }
    }
    return 0;
}

```

## Peer replies

The assignment also requires two separate replies to classmates. Those need to refer to the actual projects reviewed, so they cannot be completed before reviewing two classmates' submissions.