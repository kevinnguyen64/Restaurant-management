#include <iostream>
#include <limits>
#include <string>

// CS 210 Final Project: Restaurant Management System
// Truong Duy Nguyen

const int TABLE_COUNT = 5;

int readNumber(const std::string& prompt) {
    int number;
    while (true) {
        std::cout << prompt;
        if (std::cin >> number) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return number;
        }
        if (std::cin.eof()) return 0;
        std::cout << "Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string normalizePhone(const std::string& input) {
    std::string digits;
    for (char c : input) {
        if (c >= '0' && c <= '9') digits += c;
        else if (c != ' ' && c != '-' && c != '(' && c != ')' && c != '.' && c != '+') return "";
    }
    if (digits.size() == 11 && digits[0] == '1') digits.erase(0, 1);
    return digits.size() == 10 ? digits : "";
}

std::string displayPhone(const std::string& phone) {
    return phone.substr(0, 3) + "-" + phone.substr(3, 3) + "-" + phone.substr(6, 4);
}

void printPrice(int cents) {
    std::cout << "$" << cents / 100 << ".";
    if (cents % 100 < 10) std::cout << "0";
    std::cout << cents % 100;
}

struct Customer {
    std::string name;
    std::string phone;
};

// Hash table with separate chaining. The phone number is the key.
class CustomerHashTable {
private:
    static const int SIZE = 11;
    struct Node {
        Customer customer;
        Node* next;
    };
    Node* buckets[SIZE];

    int hash(const std::string& phone) const {
        int result = 0;
        for (char c : phone) result = (result * 31 + c - '0') % SIZE;
        return result;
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
    Customer* find(const std::string& phone) {
        if (phone.size() != 10) return nullptr;
        for (Node* node = buckets[hash(phone)]; node != nullptr; node = node->next) {
            if (node->customer.phone == phone) return &node->customer;
        }
        return nullptr;
    }
    bool add(const std::string& name, const std::string& phone) {
        if (name.empty() || phone.size() != 10 || find(phone) != nullptr) return false;
        int index = hash(phone);
        buckets[index] = new Node{{name, phone}, buckets[index]};
        return true;
    }
    void remove(const std::string& phone) {
        if (phone.size() != 10) return;
        int index = hash(phone);
        Node* previous = nullptr;
        Node* current = buckets[index];
        while (current != nullptr) {
            if (current->customer.phone == phone) {
                if (previous == nullptr) buckets[index] = current->next;
                else previous->next = current->next;
                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }
};

// Linked queue for customers waiting to be seated.
class WaitingQueue {
private:
    struct Node {
        std::string phone;
        Node* next;
    };
    Node* first;
    Node* last;

public:
    WaitingQueue() : first(nullptr), last(nullptr) {}
    ~WaitingQueue() {
        while (first != nullptr) {
            Node* old = first;
            first = first->next;
            delete old;
        }
    }
    bool empty() const { return first == nullptr; }
    void add(const std::string& phone) {
        Node* node = new Node{phone, nullptr};
        if (last == nullptr) first = node;
        else last->next = node;
        last = node;
    }
    void print(CustomerHashTable& customers) const {
        if (empty()) {
            std::cout << "Waitlist is empty.\n";
            return;
        }
        std::cout << "\nWAITLIST (in arrival order)\n";
        int position = 1;
        for (Node* node = first; node != nullptr; node = node->next) {
            Customer* customer = customers.find(node->phone);
            if (customer != nullptr) {
                std::cout << position << ". " << customer->name << " ("
                          << displayPhone(customer->phone) << ")\n";
            }
            ++position;
        }
    }
    // Return the selected customer's phone and remove that person from the queue.
    std::string removeAt(int position) {
        if (position < 1) return "";
        Node* current = first;
        Node* previous = nullptr;
        for (int i = 1; i < position && current != nullptr; ++i) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) return "";
        if (previous == nullptr) first = current->next;
        else previous->next = current->next;
        if (last == current) last = previous;
        std::string phone = current->phone;
        delete current;
        return phone;
    }
    std::string phoneAt(int position) const {
        if (position < 1) return "";
        Node* current = first;
        for (int i = 1; i < position && current != nullptr; ++i) current = current->next;
        return current == nullptr ? "" : current->phone;
    }
};

struct FoodItem {
    int id;
    std::string name;
    int priceCents;
};

// Binary search tree. In-order traversal displays the menu by food ID.
class MenuTree {
private:
    struct Node {
        FoodItem food;
        Node* left;
        Node* right;
    };
    Node* root;
    Node* insert(Node* current, int id, const std::string& name, int price) {
        if (current == nullptr) return new Node{{id, name, price}, nullptr, nullptr};
        if (id < current->food.id) current->left = insert(current->left, id, name, price);
        else if (id > current->food.id) current->right = insert(current->right, id, name, price);
        return current;
    }
    void printInOrder(Node* current) const {
        if (current == nullptr) return;
        printInOrder(current->left);
        std::cout << current->food.id << ". " << current->food.name << "  ";
        printPrice(current->food.priceCents);
        std::cout << "\n";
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
        root = insert(root, 3, "Salad", 900);
        root = insert(root, 1, "Burger", 1200);
        root = insert(root, 4, "Pasta", 1300);
        root = insert(root, 2, "Pizza", 1400);
    }
    ~MenuTree() { clear(root); }
    const FoodItem* find(int id) const {
        Node* node = root;
        while (node != nullptr) {
            if (id == node->food.id) return &node->food;
            node = (id < node->food.id) ? node->left : node->right;
        }
        return nullptr;
    }
    void print() const {
        std::cout << "\nFOOD MENU\n";
        printInOrder(root);
    }
};

struct Ticket {
    int number;
    int table;
    std::string customer;
    std::string food;
    int priceCents;
    bool paid;
};

// Linked list of tickets, keeping paid tickets as history.
class TicketList {
private:
    struct Node {
        Ticket ticket;
        Node* next;
    };
    Node* head;
    Node* tail;
    int nextNumber;
public:
    TicketList() : head(nullptr), tail(nullptr), nextNumber(1001) {}
    ~TicketList() {
        while (head != nullptr) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    }
    void add(int table, const std::string& customer, const FoodItem& food) {
        Ticket ticket{nextNumber++, table, customer, food.name, food.priceCents, false};
        Node* node = new Node{ticket, nullptr};
        if (tail == nullptr) head = node;
        else tail->next = node;
        tail = node;
        std::cout << "Added " << food.name << " to table " << table
                  << " (ticket #" << ticket.number << ").\n";
    }
    int amountDue(int table) const {
        int total = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->ticket.table == table && !node->ticket.paid) total += node->ticket.priceCents;
        }
        return total;
    }
    int payTable(int table) {
        int count = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->ticket.table == table && !node->ticket.paid) {
                node->ticket.paid = true;
                ++count;
            }
        }
        return count;
    }
    void printTable(int table, const std::string& name) const {
        std::cout << "\nTICKETS FOR TABLE " << table << " (" << name << ")\n";
        int count = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            const Ticket& ticket = node->ticket;
            if (ticket.table == table && !ticket.paid) {
                std::cout << "#" << ticket.number << " " << ticket.food << "  ";
                printPrice(ticket.priceCents);
                std::cout << "  UNPAID\n";
                ++count;
            }
        }
        if (count == 0) std::cout << "No unpaid tickets for this table.\n";
        std::cout << "TOTAL DUE: ";
        printPrice(amountDue(table));
        std::cout << "\n";
    }
    void printAll() const {
        std::cout << "\nALL FOOD TICKETS\n";
        if (head == nullptr) {
            std::cout << "No tickets yet.\n";
            return;
        }
        for (Node* node = head; node != nullptr; node = node->next) {
            const Ticket& ticket = node->ticket;
            std::cout << "#" << ticket.number << " | Table " << ticket.table
                      << " | " << ticket.customer << " | " << ticket.food << " | ";
            printPrice(ticket.priceCents);
            std::cout << " | " << (ticket.paid ? "PAID" : "UNPAID") << "\n";
        }
    }
    void pendingCounts(int counts[]) const {
        for (int i = 0; i < TABLE_COUNT; ++i) counts[i] = 0;
        for (Node* node = head; node != nullptr; node = node->next) {
            if (!node->ticket.paid && node->ticket.table >= 1 &&
                node->ticket.table <= TABLE_COUNT) ++counts[node->ticket.table - 1];
        }
    }
};

// Graph of restaurant areas. BFS finds a route with fewest hallways.
class RestaurantGraph {
private:
    static const int SIZE = 6;
    struct Edge { int to; Edge* next; };
    Edge* neighbors[SIZE];
    const std::string names[SIZE] = {
        "Entrance", "Waiting Area", "Dining Area", "Kitchen", "Storage", "Register"
    };
    void connectOneWay(int a, int b) {
        neighbors[a] = new Edge{b, neighbors[a]};
    }
    void connect(int a, int b) {
        connectOneWay(a, b);
        connectOneWay(b, a);
    }
public:
    RestaurantGraph() {
        for (int i = 0; i < SIZE; ++i) neighbors[i] = nullptr;
        connect(0, 1);
        connect(1, 2);
        connect(2, 3);
        connect(3, 4);
        connect(2, 5);
        connect(5, 0);
    }
    ~RestaurantGraph() {
        for (int i = 0; i < SIZE; ++i) {
            while (neighbors[i] != nullptr) {
                Edge* old = neighbors[i];
                neighbors[i] = neighbors[i]->next;
                delete old;
            }
        }
    }
    void route() const {
        std::cout << "\nRESTAURANT AREAS\n";
        for (int i = 0; i < SIZE; ++i) std::cout << i + 1 << ". " << names[i] << "\n";
        int start = readNumber("Start area: ");
        int finish = readNumber("Destination area: ");
        if (start < 1 || start > SIZE || finish < 1 || finish > SIZE) {
            std::cout << "Invalid area.\n";
            return;
        }
        --start;
        --finish;
        int previous[SIZE];
        bool visited[SIZE] = {false};
        int queue[SIZE];
        int front = 0, back = 0;
        for (int i = 0; i < SIZE; ++i) previous[i] = -1;
        queue[back++] = start;
        visited[start] = true;
        while (front < back) {
            int current = queue[front++];
            for (Edge* edge = neighbors[current]; edge != nullptr; edge = edge->next) {
                if (!visited[edge->to]) {
                    visited[edge->to] = true;
                    previous[edge->to] = current;
                    queue[back++] = edge->to;
                }
            }
        }
        if (!visited[finish]) {
            std::cout << "No route found.\n";
            return;
        }
        int path[SIZE];
        int length = 0;
        for (int current = finish; current != -1; current = previous[current]) {
            path[length++] = current;
        }
        std::cout << "Shortest route: ";
        for (int i = length - 1; i >= 0; --i) {
            std::cout << names[path[i]];
            if (i > 0) std::cout << " -> ";
        }
        std::cout << "\nHallways used: " << length - 1 << "\n";
    }
};

void showTables(const std::string tables[], CustomerHashTable& customers) {
    std::cout << "\nTABLES\n";
    for (int i = 0; i < TABLE_COUNT; ++i) {
        Customer* customer = customers.find(tables[i]);
        std::cout << i + 1 << ". ";
        if (customer == nullptr) std::cout << "Available\n";
        else std::cout << customer->name << " (" << displayPhone(customer->phone) << ")\n";
    }
}

void waitlistMenu(WaitingQueue& waiting, CustomerHashTable& customers,
                  std::string tables[]) {
    waiting.print(customers);
    if (waiting.empty()) return;
    int position = readNumber("Customer number to seat (0 = back): ");
    if (position == 0) return;
    std::string phone = waiting.phoneAt(position);
    if (phone.empty()) {
        std::cout << "That customer is not on the waitlist.\n";
        return;
    }
    showTables(tables, customers);
    int table = readNumber("Available table number (0 = cancel): ");
    if (table == 0) return;
    if (table < 1 || table > TABLE_COUNT || !tables[table - 1].empty()) {
        std::cout << "That table is not available. Customer stays on waitlist.\n";
        return;
    }
    waiting.removeAt(position);
    tables[table - 1] = phone;
    Customer* customer = customers.find(phone);
    std::cout << "Seated " << (customer ? customer->name : "customer")
              << " at table " << table << ".\n";
}

void manageTable(int table, const std::string tables[], CustomerHashTable& customers,
                 TicketList& tickets, MenuTree& menu, std::string editableTables[]) {
    Customer* customer = customers.find(tables[table - 1]);
    if (customer == nullptr) {
        std::cout << "Table " << table << " is available. Seat someone from the waitlist first.\n";
        return;
    }
    while (true) {
        std::cout << "\nTABLE " << table << " | " << customer->name << "\n";
        std::cout << "1. Order food\n2. View table tickets\n3. Complete / Pay / Clear table\n0. Back\n";
        int choice = readNumber("Choose an option: ");
        if (choice == 0) return;
        if (choice == 1) {
            while (true) {
                menu.print();
                int foodId = readNumber("Food number to add (0 = done): ");
                if (foodId == 0) break;
                const FoodItem* food = menu.find(foodId);
                if (food == nullptr) {
                    std::cout << "Choose a food number from the menu.\n";
                    continue;
                }
                tickets.add(table, customer->name, *food);
            }
        } else if (choice == 2) {
            tickets.printTable(table, customer->name);
        } else if (choice == 3) {
            tickets.printTable(table, customer->name);
            std::cout << "Confirm payment and clear this table? (y/n): ";
            std::string answer;
            std::getline(std::cin, answer);
            if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES") {
                int total = tickets.amountDue(table);
                int paid = tickets.payTable(table);
                std::string name = customer->name;
                std::string phone = tables[table - 1];
                editableTables[table - 1].clear();
                customers.remove(phone);
                std::cout << "Payment recorded for " << name << ": ";
                printPrice(total);
                std::cout << " (" << paid << " ticket(s)). Table " << table
                          << " is now AVAILABLE.\n";
                return;
            }
            std::cout << "Payment cancelled. Table remains occupied.\n";
        } else {
            std::cout << "Invalid option.\n";
        }
    }
}

void showBusiestTables(const TicketList& tickets) {
    int counts[TABLE_COUNT];
    tickets.pendingCounts(counts);
    int ordered[TABLE_COUNT] = {1, 2, 3, 4, 5};
    // Insertion sort by ticket count, descending.
    for (int i = 1; i < TABLE_COUNT; ++i) {
        int table = ordered[i];
        int j = i - 1;
        while (j >= 0 && counts[ordered[j] - 1] < counts[table - 1]) {
            ordered[j + 1] = ordered[j];
            --j;
        }
        ordered[j + 1] = table;
    }
    std::cout << "\nTABLES SORTED BY UNPAID FOOD TICKETS\n";
    for (int i = 0; i < TABLE_COUNT; ++i) {
        std::cout << "Table " << ordered[i] << ": " << counts[ordered[i] - 1] << " ticket(s)\n";
    }
}

int main() {
    CustomerHashTable customers;
    WaitingQueue waiting;
    TicketList tickets;
    MenuTree menu;
    RestaurantGraph graph;
    std::string tables[TABLE_COUNT];

    while (true) {
        std::cout << "\n========== RESTAURANT MANAGEMENT ==========\n";
        std::cout << "1. Add customer to waitlist\n";
        std::cout << "2. View waitlist / Seat customer\n";
        std::cout << "3. View tables / Order / Pay\n";
        std::cout << "4. View all food tickets\n";
        std::cout << "5. Show food menu\n";
        std::cout << "6. Other tools (graph and sorting)\n";
        std::cout << "0. Exit\n";
        int choice = readNumber("Choose an option: ");
        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }
        if (choice == 1) {
            std::string name, inputPhone;
            std::cout << "Customer name: ";
            std::getline(std::cin, name);
            std::cout << "Phone number: ";
            std::getline(std::cin, inputPhone);
            std::string phone = normalizePhone(inputPhone);
            if (customers.add(name, phone)) {
                waiting.add(phone);
                std::cout << name << " added to waitlist.\n";
            } else {
                std::cout << "Could not add customer. Enter a name and a unique 10-digit phone number.\n";
            }
        } else if (choice == 2) {
            waitlistMenu(waiting, customers, tables);
        } else if (choice == 3) {
            showTables(tables, customers);
            int table = readNumber("Table number to manage (0 = back): ");
            if (table == 0) continue;
            if (table < 1 || table > TABLE_COUNT) {
                std::cout << "Invalid table number.\n";
                continue;
            }
            manageTable(table, tables, customers, tickets, menu, tables);
        } else if (choice == 4) {
            tickets.printAll();
        } else if (choice == 5) {
            menu.print();
        } else if (choice == 6) {
            std::cout << "1. Find restaurant route (graph)\n";
            std::cout << "2. Show busiest tables (insertion sort)\n";
            int tool = readNumber("Choose an option (0 = back): ");
            if (tool == 1) graph.route();
            else if (tool == 2) showBusiestTables(tickets);
            else if (tool != 0) std::cout << "Invalid option.\n";
        } else {
            std::cout << "Invalid option.\n";
        }
    }
    return 0;
}
