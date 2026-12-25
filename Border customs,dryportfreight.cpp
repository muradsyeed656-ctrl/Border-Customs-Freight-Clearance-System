#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAX_VERTICES = 20;
const int HASH_SIZE = 11;
const int MAX_CARGO = 50;
const int INF = 1000000000;

// ================= INPUT FUNCTIONS =================

int getNumber(string message) {
    int n;
    while (true) {
        cout << message;
        if (cin >> n)
            return n;
        cout << "Invalid input. Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getText(string message) {
    string s;
    cout << message;
    getline(cin >> ws, s);
    return s;
}

// ================= DATA STRUCTURES =================

struct GDRecord {
    int gdNumber;
    string importer;
    int duty;
    GDRecord* next;
};

struct Cargo {
    int gdNumber;
    string importer;
    string cargoType;
    int priority;
};

struct StackNode {
    string step;
    StackNode* next;
};

struct QueueNode {
    Cargo cargo;
    QueueNode* next;
};

// ================= GRAPH =================

class Graph {
private:
    string locations[MAX_VERTICES];
    int adj[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;

    void recursiveDFS(int current, bool visited[]) {
        visited[current] = true;
        cout << locations[current] << endl;
        for (int i = 0; i < vertexCount; i++) {
            if (adj[current][i] > 0 && !visited[i])
                recursiveDFS(i, visited);
        }
    }

public:
    Graph() {
        vertexCount = 0;
        for (int i = 0; i < MAX_VERTICES; i++)
            for (int j = 0; j < MAX_VERTICES; j++)
                adj[i][j] = 0;

        string names[] = {
            "Main Entry Gate",
            "Document Verification",
            "Customs Office",
            "X-Ray Scanner",
            "Physical Inspection",
            "Duty Assessment",
            "Security Checkpoint",
            "Container Yard",
            "Warehouse A",
            "Exit Gate"
        };

        for (int i = 0; i < 10; i++)
            addVertex(names[i]);

        addEdge(0, 1, 4);
        addEdge(0, 2, 7);
        addEdge(1, 3, 3);
        addEdge(2, 3, 2);
        addEdge(3, 4, 5);
        addEdge(4, 5, 3);
        addEdge(5, 6, 4);
        addEdge(6, 7, 2);
        addEdge(7, 8, 3);
        addEdge(8, 9, 2);
        addEdge(1, 2, 5);
        addEdge(2, 5, 8);
        addEdge(3, 6, 6);
        addEdge(4, 7, 7);
        addEdge(5, 8, 5);
        addEdge(6, 9, 9);
    }

    int getVertexCount() const {
        return vertexCount;
    }

    void displayLocations() const {
        cout << "\n--- CUSTOMS LOCATIONS ---\n";
        for (int i = 0; i < vertexCount; i++)
            cout << i << " - " << locations[i] << endl;
    }

    void displayMatrix() const {
        cout << "\n--- ADJACENCY MATRIX ---\n";
        cout << "    ";
        for (int i = 0; i < vertexCount; i++)
            cout << i << "\t";
        cout << endl;
        for (int i = 0; i < vertexCount; i++) {
            cout << i << "   ";
            for (int j = 0; j < vertexCount; j++)
                cout << adj[i][j] << "\t";
            cout << endl;
        }
        cout << "0 = No direct connection\n";
    }

    void addVertex(string name) {
        if (vertexCount >= MAX_VERTICES) {
            cout << "Maximum capacity reached.\n";
            return;
        }
        locations[vertexCount] = name;
        for (int i = 0; i <= vertexCount; i++) {
            adj[vertexCount][i] = 0;
            adj[i][vertexCount] = 0;
        }
        cout << "Location added. ID: " << vertexCount << endl;
        vertexCount++;
    }

    void deleteVertex(int id) {
        if (id < 0 || id >= vertexCount) {
            cout << "Invalid ID.\n";
            return;
        }
        for (int i = id; i < vertexCount - 1; i++)
            locations[i] = locations[i + 1];
        for (int i = id; i < vertexCount - 1; i++)
            for (int j = 0; j < vertexCount; j++)
                adj[i][j] = adj[i + 1][j];
        for (int j = id; j < vertexCount - 1; j++)
            for (int i = 0; i < vertexCount - 1; i++)
                adj[i][j] = adj[i][j + 1];
        vertexCount--;
        for (int i = 0; i < MAX_VERTICES; i++) {
            adj[vertexCount][i] = 0;
            adj[i][vertexCount] = 0;
        }
        cout << "Location deleted. Vertex IDs have been updated.\n";
    }

    void addEdge(int s, int d, int w) {
        if (s < 0 || d < 0 || s >= vertexCount ||
            d >= vertexCount || s == d || w <= 0) {
            cout << "Invalid connection.\n";
            return;
        }
        adj[s][d] = w;
        adj[d][s] = w;
        cout << "Connection added.\n";
    }

    void deleteEdge(int s, int d) {
        if (s < 0 || d < 0 || s >= vertexCount ||
            d >= vertexCount || s == d) {
            cout << "Invalid IDs.\n";
            return;
        }
        if (adj[s][d] == 0) {
            cout << "Connection does not exist.\n";
            return;
        }
        adj[s][d] = 0;
        adj[d][s] = 0;
        cout << "Connection deleted.\n";
    }

    void dfs(int start) {
        if (start < 0 || start >= vertexCount) {
            cout << "Invalid starting location.\n";
            return;
        }
        bool visited[MAX_VERTICES] = {false};
        cout << "\n--- RECURSIVE DFS ---\n";
        recursiveDFS(start, visited);
    }

    void bfs(int start) {
        if (start < 0 || start >= vertexCount) {
            cout << "Invalid starting location.\n";
            return;
        }
        bool visited[MAX_VERTICES] = {false};
        int queue[MAX_VERTICES];
        int front = 0, rear = 0;
        queue[rear++] = start;
        visited[start] = true;
        cout << "\n--- BFS TRAVERSAL ---\n";
        while (front < rear) {
            int current = queue[front++];
            cout << locations[current] << endl;
            for (int i = 0; i < vertexCount; i++) {
                if (adj[current][i] > 0 && !visited[i]) {
                    visited[i] = true;
                    queue[rear++] = i;
                }
            }
        }
    }

    void dijkstra(int source, int destination) {
        if (source < 0 || destination < 0 ||
            source >= vertexCount || destination >= vertexCount) {
            cout << "Invalid IDs.\n";
            return;
        }
        int distance[MAX_VERTICES];
        int parent[MAX_VERTICES];
        bool visited[MAX_VERTICES] = {false};
        for (int i = 0; i < vertexCount; i++) {
            distance[i] = INF;
            parent[i] = -1;
        }
        distance[source] = 0;
        for (int count = 0; count < vertexCount; count++) {
            int current = -1;
            int smallest = INF;
            for (int i = 0; i < vertexCount; i++) {
                if (!visited[i] && distance[i] < smallest) {
                    smallest = distance[i];
                    current = i;
                }
            }
            if (current == -1)
                break;
            visited[current] = true;
            for (int next = 0; next < vertexCount; next++) {
                if (adj[current][next] > 0 &&
                    !visited[next] &&
                    distance[current] + adj[current][next] < distance[next]) {
                    distance[next] = distance[current] + adj[current][next];
                    parent[next] = current;
                }
            }
        }
        if (distance[destination] == INF) {
            cout << "No route exists.\n";
            return;
        }
        int path[MAX_VERTICES];
        int length = 0;
        int current = destination;
        while (current != -1 && length < MAX_VERTICES) {
            path[length++] = current;
            current = parent[current];
        }
        cout << "\n--- DIJKSTRA SHORTEST ROUTE ---\n";
        for (int i = length - 1; i >= 0; i--) {
            cout << locations[path[i]];
            if (i > 0)
                cout << " -> ";
        }
        cout << "\nTotal processing and travel time: "
             << distance[destination] << " minutes\n";
    }

    void primMST() {
        if (vertexCount == 0) {
            cout << "Graph is empty.\n";
            return;
        }
        int key[MAX_VERTICES];
        int parent[MAX_VERTICES];
        bool inMST[MAX_VERTICES] = {false};
        for (int i = 0; i < vertexCount; i++) {
            key[i] = INF;
            parent[i] = -1;
        }
        key[0] = 0;
        int totalCost = 0;
        int selectedEdges = 0;
        cout << "\n--- PRIM MINIMUM SPANNING TREE ---\n";
        for (int count = 0; count < vertexCount; count++) {
            int current = -1;
            int smallest = INF;
            for (int i = 0; i < vertexCount; i++) {
                if (!inMST[i] && key[i] < smallest) {
                    smallest = key[i];
                    current = i;
                }
            }
            if (current == -1) {
                cout << "Graph is disconnected. Complete MST does not exist.\n";
                return;
            }
            inMST[current] = true;
            if (parent[current] != -1) {
                cout << locations[parent[current]]
                     << " -> " << locations[current]
                     << " : " << key[current] << " minutes\n";
                totalCost += key[current];
                selectedEdges++;
            }
            for (int next = 0; next < vertexCount; next++) {
                if (adj[current][next] > 0 &&
                    !inMST[next] &&
                    adj[current][next] < key[next]) {
                    key[next] = adj[current][next];
                    parent[next] = current;
                }
            }
        }
        cout << "Selected edges: " << selectedEdges << endl;
        cout << "Total minimum network cost: "
             << totalCost << " minutes\n";
    }

    void menu() {
        int choice;
        do {
            cout << "\n========== GRAPH MANAGEMENT ==========\n";
            cout << "1. Display Locations\n";
            cout << "2. Display Adjacency Matrix\n";
            cout << "3. Add Vertex\n";
            cout << "4. Delete Vertex\n";
            cout << "5. Add Edge\n";
            cout << "6. Delete Edge\n";
            cout << "7. Recursive DFS\n";
            cout << "8. BFS\n";
            cout << "9. Dijkstra Shortest Path\n";
            cout << "10. Prim MST\n";
            cout << "0. Back\n";
            choice = getNumber("Enter choice: ");
            switch (choice) {
                case 1:
                    displayLocations();
                    break;
                case 2:
                    displayMatrix();
                    break;
                case 3:
                    addVertex(getText("Location name: "));
                    break;
                case 4:
                    displayLocations();
                    deleteVertex(getNumber("Vertex ID: "));
                    break;
                case 5: {
                    displayLocations();
                    int s = getNumber("Source ID: ");
                    int d = getNumber("Destination ID: ");
                    int w = getNumber("Weight: ");
                    addEdge(s, d, w);
                    break;
                }
                case 6: {
                    displayLocations();
                    int s = getNumber("Source ID: ");
                    int d = getNumber("Destination ID: ");
                    deleteEdge(s, d);
                    break;
                }
                case 7:
                    displayLocations();
                    dfs(getNumber("Starting ID: "));
                    break;
                case 8:
                    displayLocations();
                    bfs(getNumber("Starting ID: "));
                    break;
                case 9: {
                    displayLocations();
                    int s = getNumber("Source ID: ");
                    int d = getNumber("Destination ID: ");
                    dijkstra(s, d);
                    break;
                }
                case 10:
                    primMST();
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

// ================= HASH TABLE =================

class HashTable {
private:
    GDRecord* table[HASH_SIZE];
    int hashFunction(int key) const {
        return key % HASH_SIZE;
    }
public:
    HashTable() {
        for (int i = 0; i < HASH_SIZE; i++)
            table[i] = NULL;
        insert(1001, "Ali Traders", 15000);
        insert(1012, "Global Imports", 22000);
        insert(1023, "Star Logistics", 18000);
        insert(1034, "Pak Enterprises", 25000);
        insert(1045, "Prime Cargo", 12000);
        insert(1056, "Fast Freight", 30000);
        insert(1067, "National Imports", 19000);
        insert(1078, "Blue Ocean Traders", 27000);
        insert(1089, "Eastern Goods", 16000);
        insert(1100, "United Shipping", 21000);
        insert(1111, "Silver Line Imports", 24000);
        insert(1122, "Modern Traders", 17000);
    }
    bool insert(int gd, string importer, int duty) {
        if (gd <= 0 || duty < 0 || importer.empty()) {
            cout << "Invalid record.\n";
            return false;
        }
        int index = hashFunction(gd);
        GDRecord* current = table[index];
        while (current != NULL) {
            if (current->gdNumber == gd) {
                cout << "GD number already exists.\n";
                return false;
            }
            current = current->next;
        }
        GDRecord* node = new GDRecord;
        node->gdNumber = gd;
        node->importer = importer;
        node->duty = duty;
        node->next = table[index];
        table[index] = node;
        cout << "Record inserted in bucket " << index << ".\n";
        return true;
    }
    void search(int gd) const {
        if (gd <= 0) {
            cout << "Invalid GD number.\n";
            return;
        }
        int index = hashFunction(gd);
        GDRecord* current = table[index];
        while (current != NULL) {
            if (current->gdNumber == gd) {
                cout << "\nRecord found!\n";
                cout << "GD Number: " << current->gdNumber << endl;
                cout << "Importer: " << current->importer << endl;
                cout << "Duty: " << current->duty << endl;
                cout << "Bucket: " << index << endl;
                return;
            }
            current = current->next;
        }
        cout << "Record not found.\n";
    }
    void display() const {
        cout << "\n--- GD HASH TABLE ---\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "Bucket " << i << ": ";
            GDRecord* current = table[i];
            if (current == NULL)
                cout << "NULL";
            while (current != NULL) {
                cout << "[GD " << current->gdNumber
                     << ", " << current->importer
                     << ", Duty " << current->duty << "]";
                if (current->next != NULL)
                    cout << " -> ";
                current = current->next;
            }
            cout << endl;
        }
    }
    void deleteRecord(int gd) {
        if (gd <= 0) {
            cout << "Invalid GD number.\n";
            return;
        }
        int index = hashFunction(gd);
        GDRecord* current = table[index];
        GDRecord* previous = NULL;
        while (current != NULL) {
            if (current->gdNumber == gd) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                cout << "Record deleted.\n";
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Record not found.\n";
    }
    ~HashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            GDRecord* current = table[i];
            while (current != NULL) {
                GDRecord* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
    void menu() {
        int choice;
        do {
            cout << "\n========== HASH TABLE ==========\n";
            cout << "1. Insert Record\n";
            cout << "2. Search Record\n";
            cout << "3. Display Table\n";
            cout << "4. Delete Record\n";
            cout << "0. Back\n";
            choice = getNumber("Enter choice: ");
            switch (choice) {
                case 1: {
                    int gd = getNumber("GD Number: ");
                    string name = getText("Importer Name: ");
                    int duty = getNumber("Duty Amount: ");
                    insert(gd, name, duty);
                    break;
                }
                case 2:
                    search(getNumber("GD Number: "));
                    break;
                case 3:
                    display();
                    break;
                case 4:
                    deleteRecord(getNumber("GD Number: "));
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

// ================= PRIORITY QUEUE / MAX HEAP =================

class PriorityQueue {
private:
    Cargo heap[MAX_CARGO];
    int size;
    void swapCargo(Cargo &a, Cargo &b) {
        Cargo temp = a;
        a = b;
        b = temp;
    }
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[parent].priority >= heap[index].priority)
                break;
            swapCargo(heap[parent], heap[index]);
            index = parent;
        }
    }
    void heapifyDown(int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            if (left < size &&
                heap[left].priority > heap[largest].priority)
                largest = left;
            if (right < size &&
                heap[right].priority > heap[largest].priority)
                largest = right;
            if (largest == index)
                break;
            swapCargo(heap[index], heap[largest]);
            index = largest;
        }
    }
public:
    PriorityQueue() {
        size = 0;
        enqueue(1001, "Ali Traders", "Perishable Food", 5);
        enqueue(1012, "Global Imports", "Diplomatic Cargo", 5);
        enqueue(1023, "Star Logistics", "Electronics", 3);
        enqueue(1034, "Pak Enterprises", "Medical Supplies", 5);
        enqueue(1045, "Prime Cargo", "Textiles", 2);
        enqueue(1056, "Fast Freight", "Fresh Fruits", 4);
        enqueue(1067, "National Imports", "Machinery", 2);
        enqueue(1078, "Blue Ocean Traders", "Frozen Food", 4);
        enqueue(1089, "Eastern Goods", "Furniture", 1);
        enqueue(1100, "United Shipping", "Medicine", 5);
        enqueue(1111, "Silver Line Imports", "Chemicals", 3);
        enqueue(1122, "Modern Traders", "Vegetables", 4);
    }
    void enqueue(int gd, string importer, string type, int priority) {
        if (size >= MAX_CARGO) {
            cout << "Priority queue is full.\n";
            return;
        }
        if (gd <= 0 || importer.empty() || type.empty() ||
            priority < 1 || priority > 5) {
            cout << "Invalid cargo information. Priority must be 1-5.\n";
            return;
        }
        Cargo c;
        c.gdNumber = gd;
        c.importer = importer;
        c.cargoType = type;
        c.priority = priority;
        heap[size] = c;
        heapifyUp(size);
        size++;
        cout << "Cargo added successfully.\n";
    }
    void dequeue() {
        if (size == 0) {
            cout << "Priority queue is empty.\n";
            return;
        }
        Cargo highest = heap[0];
        cout << "\n--- HIGHEST PRIORITY CARGO ---\n";
        cout << "GD Number: " << highest.gdNumber << endl;
        cout << "Importer: " << highest.importer << endl;
        cout << "Cargo: " << highest.cargoType << endl;
        cout << "Priority: " << highest.priority << endl;
        heap[0] = heap[size - 1];
        size--;
        if (size > 0)
            heapifyDown(0);
    }
    void display() const {
        cout << "\n--- PRIORITY QUEUE ---\n";
        if (size == 0) {
            cout << "Queue is empty.\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << "GD: " << heap[i].gdNumber
                 << " | Importer: " << heap[i].importer
                 << " | Cargo: " << heap[i].cargoType
                 << " | Priority: " << heap[i].priority << endl;
        }
        cout << "Note: Higher priority number means greater urgency.\n";
    }
    void menu() {
        int choice;
        do {
            cout << "\n========== CARGO PRIORITY QUEUE ==========\n";
            cout << "1. Enqueue Cargo\n";
            cout << "2. Dequeue Highest Priority Cargo\n";
            cout << "3. Display Heap\n";
            cout << "0. Back\n";
            choice = getNumber("Enter choice: ");
            switch (choice) {
                case 1: {
                    int gd = getNumber("GD Number: ");
                    string name = getText("Importer Name: ");
                    string type = getText("Cargo Type: ");
                    int priority = getNumber("Priority (1-5): ");
                    enqueue(gd, name, type, priority);
                    break;
                }
                case 2:
                    dequeue();
                    break;
                case 3:
                    display();
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

// ================= INSPECTION HISTORY STACK =================

class InspectionStack {
private:
    StackNode* top;
public:
    InspectionStack() {
        top = NULL;
    }
    void push(string step) {
        StackNode* node = new StackNode;
        node->step = step;
        node->next = top;
        top = node;
        cout << "Inspection step recorded.\n";
    }
    void pop() {
        if (top == NULL) {
            cout << "Inspection history is empty.\n";
            return;
        }
        StackNode* temp = top;
        cout << "Undo inspection step: " << top->step << endl;
        top = top->next;
        delete temp;
    }
    void display() const {
        cout << "\n--- INSPECTION HISTORY ---\n";
        if (top == NULL) {
            cout << "No inspection history.\n";
            return;
        }
        StackNode* current = top;
        while (current != NULL) {
            cout << current->step << endl;
            current = current->next;
        }
    }
    ~InspectionStack() {
        while (top != NULL) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }
    void menu() {
        int choice;
        do {
            cout << "\n========== INSPECTION HISTORY ==========\n";
            cout << "1. Record Inspection Step\n";
            cout << "2. Undo Last Step\n";
            cout << "3. Display History\n";
            cout << "0. Back\n";
            choice = getNumber("Enter choice: ");
            switch (choice) {
                case 1:
                    push(getText("Enter inspection step: "));
                    break;
                case 2:
                    pop();
                    break;
                case 3:
                    display();
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

// ================= WAITING QUEUE (FIFO) =================

class WaitingQueue {
private:
    QueueNode* front;
    QueueNode* rear;
public:
    WaitingQueue() {
        front = NULL;
        rear = NULL;
        enqueue(1001, "Ali Traders", "Perishable Food", 1);
        enqueue(1012, "Global Imports", "Diplomatic Cargo", 1);
        enqueue(1023, "Star Logistics", "Electronics", 1);
        enqueue(1034, "Pak Enterprises", "Medical Supplies", 1);
        enqueue(1045, "Prime Cargo", "Textiles", 1);
    }
    void enqueue(int gd, string importer, string type, int priority) {
        if (gd <= 0 || importer.empty() || type.empty()) {
            cout << "Invalid cargo information.\n";
            return;
        }
        QueueNode* node = new QueueNode;
        node->cargo.gdNumber = gd;
        node->cargo.importer = importer;
        node->cargo.cargoType = type;
        node->cargo.priority = priority;
        node->next = NULL;
        if (rear == NULL) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        cout << "Cargo added to waiting queue.\n";
    }
    void dequeue() {
        if (front == NULL) {
            cout << "Waiting queue is empty.\n";
            return;
        }
        QueueNode* temp = front;
        cout << "\n--- CARGO SERVED (FIFO) ---\n";
        cout << "GD Number: " << temp->cargo.gdNumber << endl;
        cout << "Importer: " << temp->cargo.importer << endl;
        cout << "Cargo: " << temp->cargo.cargoType << endl;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        delete temp;
    }
    void display() const {
        cout << "\n--- WAITING QUEUE ---\n";
        if (front == NULL) {
            cout << "Queue is empty.\n";
            return;
        }
        QueueNode* current = front;
        while (current != NULL) {
            cout << "GD: " << current->cargo.gdNumber
                 << " | Importer: " << current->cargo.importer
                 << " | Cargo: " << current->cargo.cargoType << endl;
            current = current->next;
        }
        cout << "Note: First come, first served (FIFO).\n";
    }
    ~WaitingQueue() {
        while (front != NULL) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
    }
    void menu() {
        int choice;
        do {
            cout << "\n========== CARGO WAITING QUEUE ==========\n";
            cout << "1. Enqueue Cargo\n";
            cout << "2. Dequeue Cargo\n";
            cout << "3. Display Queue\n";
            cout << "0. Back\n";
            choice = getNumber("Enter choice: ");
            switch (choice) {
                case 1: {
                    int gd = getNumber("GD Number: ");
                    string name = getText("Importer Name: ");
                    string type = getText("Cargo Type: ");
                    enqueue(gd, name, type, 1);
                    break;
                }
                case 2:
                    dequeue();
                    break;
                case 3:
                    display();
                    break;
                case 0:
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 0);
    }
};

// ================= MAIN PROGRAM =================

int main() {
    Graph graph;
    HashTable hashTable;
    PriorityQueue priorityQueue;
    InspectionStack history;
    WaitingQueue waitingQueue;

    int choice;
    do {
        cout << "\n============================================\n";
        cout << " BORDER CUSTOMS & DRY PORT FREIGHT ROUTER\n";
        cout << " Project ID: UKM-DSA-030\n";
        cout << "============================================\n";
        cout << "1. Graph Management\n";
        cout << "2. GD Hash Table\n";
        cout << "3. Cargo Priority Queue (Max Heap)\n";
        cout << "4. Inspection History (Stack)\n";
        cout << "5. Cargo Waiting Queue\n";
        cout << "0. Exit\n";
        choice = getNumber("Enter your choice: ");
        switch (choice) {
            case 1:
                graph.menu();
                break;
            case 2:
                hashTable.menu();
                break;
            case 3:
                priorityQueue.menu();
                break;
            case 4:
                history.menu();
                break;
            case 5:
                waitingQueue.menu();
                break;
            case 0:
                cout << "\nThank you for using Border Customs Router.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}

        
