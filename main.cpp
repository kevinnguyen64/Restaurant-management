#include <cctype>
#include <iostream>
#include <limits>
#include <string>

// CS 210 Final Project: Restaurant Management System
// Truong Duy Nguyen

struct Customer {
    std::string name;
    std::string phone;
};

// Keep only the digits. Accept common US formats such as 619-555-0123.
std::string normalizePhone(const std::string& input) {
    std::string digits;
    for (char ch : input) {
        if (ch >= '0' && ch <= '9') {
            digits += ch;
        } else if (ch != ' ' && ch != '-' && ch != '(' && ch != ')' &&
                   ch != '.' && ch != '+') {
            return "";
        }
    }
    if (digits.size() == 11 && digits[0] == '1') {
        digits.erase(0, 1);
    }
    return digits.size() == 10 ? digits : "";
}

std::string formatPhone(const std::string& phone) {
    return phone.substr(0, 3) + "-" + phone.substr(3, 3) +
           "-" + phone.substr(6, 4);
}

// Hash table: searches customers by phone number, not by an ID.
class CustomerHashTable {
private:
    static const int SIZE = 11;

    struct Node {
        Customer customer;
        Node* next;
    };

    Node* buckets[SIZE];

    int hash(const std::string& phone) const {
        int value = 0;
        for (char ch : phone) {
            value = (value * 31 + (ch - '0')) % SIZE;
        }
        return value;
    }

public:
    CustomerHashTable() {
        for (int i = 0; i < SIZE; ++i) buckets[i] = nullptr;
    }

    ~CustomerHashTable() {
        for (int i = 0; i < SIZE; ++i) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    Customer* find(const std::string& rawPhone) {
        std::string phone = normalizePhone(rawPhone);
        if (phone.empty()) return nullptr;
        Node* current = buckets[hash(phone)];
        while (current != nullptr) {
            if (current->customer.phone == phone) return &current->customer;
            current = current->next;
        }
        return nullptr;
    }

    bool add(const std::string& name, const std::string& rawPhone) {
        std::string phone = normalizePhone(rawPhone);
        if (name.empty() || phone.empty() || find(phone) != nullptr) return false;
        int index = hash(phone);
        buckets[index] = new Node{{name, phone}, buckets[index]};
        return true;
    }

    bool remove(const std::string& rawPhone) {
        std::string phone = normalizePhone(rawPhone);
        if (phone.empty()) return false;
        int index = hash(phone);
        Node* current = buckets[index];
        Node* previous = nullptr;
        while (current != nullptr) {
            if (current->customer.phone == phone) {
                if (previous == nullptr) buckets[index] = current->next;
                else previous->next = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }
};

// Queue: phone numbers wait in the order customers arrive (FIFO).
class WaitingQueue {
private:
    struct Node {
        std::string phone;
        Node* next;
    };
    Node* frontNode;
    Node* backNode;

public:
    WaitingQueue() : frontNode(nullptr), backNode(nullptr) {}

    ~WaitingQueue() {
        while (!empty()) pop();
    }

    bool empty() const { return frontNode == nullptr; }

    void push(const std::string& phone) {
        Node* node = new Node{phone, nullptr};
        if (empty()) frontNode = node;
        else backNode->next = node;
        backNode = node;
    }

    std::string front() const {
        return empty() ? "" : frontNode->phone;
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
            std::cout << "Nobody is waiting.\n";
            return;
        }
        std::cout << "Waiting list (next customer first):\n";
        Node* current = frontNode;
        int place = 1;
        while (current != nullptr) {
            Customer* customer = customers.find(current->phone);
            if (customer != nullptr) {
                std::cout << place << ". " << customer->name
                          << " (" << formatPhone(customer->phone) << ")\n";
                ++place;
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
    bool cancelled;
};

// Linked list: food tickets are appended as orders arrive.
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

    int add(int table, const std::string& food) {
        int id = nextTicketId++;
        Node* node = new Node{{id, table, food, false, false}, nullptr};
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
        return id;
    }

    bool complete(int id) {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->order.ticketId == id) {
                if (node->order.completed || node->order.cancelled) return false;
                node->order.completed = true;
                return true;
            }
        }
        return false;
    }

    bool hasPendingForTable(int table) const {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->order.tableNumber == table &&
                !node->order.completed && !node->order.cancelled) return true;
        }
        return false;
    }

    int cancelPendingForTable(int table) {
        int count = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->order.tableNumber == table &&
                !node->order.completed && !node->order.cancelled) {
                node->order.cancelled = true;
                ++count;
            }
        }
        return count;
    }

    void print() const {
        if (head == nullptr) {
            std::cout << "No tickets yet.\n";
            return;
        }
        std::cout << "Food tickets:\n";
        for (Node* node = head; node != nullptr; node = node->next) {
            const Order& order = node->order;
            const char* status = order.cancelled ? "Cancelled" :
                                 order.completed ? "Completed" : "Pending";
            std::cout << "Ticket " << order.ticketId << ", Table "
                      << order.tableNumber << ", " << order.food
                      << ", " << status << "\n";
        }
    }

    void countPending(int counts[], int tableCount) const {
        for (int i = 0; i < tableCount; ++i) counts[i] = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            const Order& order = node->order;
            if (!order.completed && !order.cancelled &&
                order.tableNumber >= 1 && order.tableNumber <= tableCount) {
                ++counts[order.tableNumber - 1];
            }
        }
    }

    void showNext() const {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (!node->order.completed && !node->order.cancelled) {
                std::cout << "Next kitchen ticket: " << node->order.ticketId
                          << ", Table " << node->order.tableNumber
                          << ", " << node->order.food << "\n";
                return;
            }
        }
        std::cout << "No pending kitchen tickets.\n";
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

void showTables(const std::string tables[], CustomerHashTable& customers) {
    std::cout << "Tables:\n";
    for (int i = 0; i < 5; ++i) {
        if (tables[i].empty()) {
            std::cout << "Table " << i + 1 << ": Available\n";
        } else {
            Customer* customer = customers.find(tables[i]);
            std::cout << "Table " << i + 1 << ": "
                      << (customer == nullptr ? "Occupied" : customer->name);
            if (customer != nullptr)
                std::cout << " (" << formatPhone(customer->phone) << ")";
            std::cout << "\n";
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

void showMainMenu(const WaitingQueue& waiting,
                  CustomerHashTable& customers,
                  const std::string tables[]) {
    int available = 0;
    for (int i = 0; i < 5; ++i) {
        if (tables[i].empty()) ++available;
    }

    std::cout << "\n=== Restaurant Management System ===\n";
    std::cout << "Available tables: " << available << " / 5\n";
    if (!waiting.empty()) {
        Customer* next = customers.find(waiting.front());
        if (next != nullptr) {
            std::cout << "NEXT CUSTOMER: " << next->name << " ("
                      << formatPhone(next->phone) << ")\n";
        }
    } else {
        std::cout << "Waiting list: Empty\n";
    }

    std::cout << "\n1. Add customer (name and phone)\n";
    std::cout << "2. Seat next customer automatically\n";
    std::cout << "3. Create food order\n";
    std::cout << "4. View food tickets\n";
    std::cout << "5. Complete a ticket\n";
    std::cout << "6. Find customer by phone\n";
    std::cout << "7. Show tables\n";
    std::cout << "8. Show waiting list\n";
    std::cout << "9. Show next kitchen ticket\n";
    std::cout << "10. Clear/check out a table\n";
    std::cout << "11. Show food menu (tree)\n";
    std::cout << "12. Find food item (tree)\n";
    std::cout << "13. Find restaurant route (graph)\n";
    std::cout << "14. Show busiest tables (insertion sort)\n";
    std::cout << "0. Exit\n";
}

int main() {
    CustomerHashTable customers;
    WaitingQueue waiting;
    OrderList orders;
    MenuTree menu;
    RestaurantGraph graph;
    std::string tables[5];  // Empty = available; otherwise store phone number.

    while (true) {
        showMainMenu(waiting, customers, tables);
        int choice = readNumber("Choose an option: ");

        if (choice == 0 || (choice == -1 && std::cin.eof())) {
            std::cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            std::string name, phone;
            std::cout << "Customer name: ";
            std::getline(std::cin, name);
            std::cout << "Phone number (10 digits): ";
            std::getline(std::cin, phone);

            if (customers.add(name, phone)) {
                waiting.push(normalizePhone(phone));
                std::cout << name << " added to the waiting list.\n";
            } else {
                std::cout << "Could not add customer. Enter a name and valid "
                             "10-digit phone number that is not already in use.\n";
            }

        } else if (choice == 2) {
            if (waiting.empty()) {
                std::cout << "Nobody is waiting.\n";
                continue;
            }

            int freeTable = -1;
            for (int i = 0; i < 5; ++i) {
                if (tables[i].empty()) {
                    freeTable = i;
                    break;
                }
            }
            if (freeTable == -1) {
                std::cout << "All tables are occupied. Clear one first.\n";
                continue;
            }

            std::string phone = waiting.front();
            waiting.pop();
            tables[freeTable] = phone;
            Customer* customer = customers.find(phone);
            std::cout << "Seated " << (customer ? customer->name : "customer")
                      << " at table " << freeTable + 1 << ".\n";
            if (!waiting.empty()) {
                Customer* next = customers.find(waiting.front());
                if (next != nullptr) {
                    std::cout << "Next waiting: " << next->name << "\n";
                }
            }

        } else if (choice == 3) {
            showTables(tables, customers);
            int table = readNumber("Table number for order (1-5): ");
            if (table < 1 || table > 5 || tables[table - 1].empty()) {
                std::cout << "Choose an occupied table to create an order.\n";
                continue;
            }
            menu.print();
            int foodId = readNumber("Food item number: ");
            const FoodItem* food = menu.find(foodId);
            if (food == nullptr) {
                std::cout << "Invalid food item.\n";
            } else {
                int id = orders.add(table, food->name);
                std::cout << "Created ticket " << id << " for table " << table
                          << " (" << food->name << ").\n";
            }

        } else if (choice == 4) {
            orders.print();

        } else if (choice == 5) {
            orders.print();
            int id = readNumber("Ticket number to complete: ");
            if (orders.complete(id)) {
                std::cout << "Ticket " << id << " marked completed.\n";
            } else {
                std::cout << "Ticket not found, cancelled, or already completed.\n";
            }

        } else if (choice == 6) {
            std::string phone;
            std::cout << "Phone number to search: ";
            std::getline(std::cin, phone);
            Customer* customer = customers.find(phone);
            if (customer == nullptr) {
                std::cout << "Customer not found.\n";
            } else {
                std::cout << "Customer: " << customer->name << ", Phone: "
                          << formatPhone(customer->phone) << "\n";
            }

        } else if (choice == 7) {
            showTables(tables, customers);

        } else if (choice == 8) {
            waiting.print(customers);

        } else if (choice == 9) {
            orders.showNext();

        } else if (choice == 10) {
            showTables(tables, customers);
            int table = readNumber("Table number to clear (1-5): ");
            if (table < 1 || table > 5 || tables[table - 1].empty()) {
                std::cout << "That table is already available or invalid.\n";
                continue;
            }

            if (orders.hasPendingForTable(table)) {
                std::cout << "This table still has pending tickets.\n";
                std::cout << "Cancel these tickets and clear the table? (y/n): ";
                std::string answer;
                std::getline(std::cin, answer);
                if (answer != "y" && answer != "Y" &&
                    answer != "yes" && answer != "YES") {
                    std::cout << "Table not cleared.\n";
                    continue;
                }
                int cancelled = orders.cancelPendingForTable(table);
                std::cout << cancelled << " unfinished ticket(s) cancelled.\n";
            }

            customers.remove(tables[table - 1]);
            tables[table - 1].clear();
            std::cout << "Table " << table << " is now available.\n";

        } else if (choice == 11) {
            menu.print();

        } else if (choice == 12) {
            int id = readNumber("Food item ID: ");
            const FoodItem* food = menu.find(id);
            if (food == nullptr) std::cout << "Food item not found.\n";
            else std::cout << "Found: " << food->id << ". " << food->name << "\n";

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
