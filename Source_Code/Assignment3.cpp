
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// ==========================================
// ASSIGNMENT 3
// UNIVERSITY LABORATORY PRINTER QUEUE
// ==========================================

const int RR = 22;
const int T = 2;
const int U = 2;
const int N = 8 + (RR % 5);

struct Record {
    int id;
    string name;
    string document;
    int pages;
    int priority;
};

// ==========================================
// PROGRAM BANNER
// ==========================================

void showBanner() {
    time_t now = time(0);
    tm *localTime = localtime(&now);

    cout << "\n========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 3\n";
    cout << "========================================================\n";
    cout << "Student Name : Muhammad Awais Azhar\n";
    cout << "Roll Number  : F24-0922\n";

    cout << "Date         : " << put_time(localTime, "%d-%m-%Y") << "\n";
    cout << "Time         : " << put_time(localTime, "%H:%M:%S") << "\n";

    cout << "========================================================\n";
}

// ==========================================
// GENERATE RECORDS
// ==========================================

void generateRecords(Record records[]) {

    string names[N] = {
        "Muhammad Awais",
        "Ali Ahmed",
        "Usman Khan",
        "Hassan Raza",
        "Bilal Ahmad",
        "Hamza Malik",
        "Ayesha Noor",
        "Sara Khan",
        "Zain Abbas",
        "Ahmed Raza"
    };

    string documents[N] = {
        "DSA Assignment",
        "Lecture Notes",
        "Project Report",
        "Lab Manual",
        "Research Paper",
        "Programming Task",
        "Class Notes",
        "Final Year Project",
        "Quiz Preparation",
        "Database Assignment"
    };

    for (int i = 0; i < N; i++) {
        records[i].id = RR * 100 + (i + 1);
        records[i].name = names[i];
        records[i].document = documents[i];
        records[i].pages = 5 + i * 2;

        records[i].priority =
            (( (i + 1) * (U + 2) + T) % 3) + 1;
    }
}

void displayRecord(Record r) {
    cout << "ID: " << r.id
         << " | Name: " << r.name
         << " | Document: " << r.document
         << " | Pages: " << r.pages
         << " | Priority: " << r.priority << "\n";
}

// ==========================================
// PART 1: QUEUE USING LINKED LIST
// ==========================================

struct QueueNode {
    Record data;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    Queue() {
        frontNode = NULL;
        rearNode = NULL;
        count = 0;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void enqueue(Record r) {
        QueueNode* newNode = new QueueNode;
        newNode->data = r;
        newNode->next = NULL;

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty! Cannot dequeue.\n";
            return;
        }

        QueueNode* temp = frontNode;

        cout << "Removed record: ";
        displayRecord(temp->data);

        frontNode = frontNode->next;
        delete temp;

        count--;

        if (frontNode == NULL) {
            rearNode = NULL;
        }
    }

    void front() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
        }
        else {
            cout << "Front record: ";
            displayRecord(frontNode->data);
        }
    }

    void showRear() {
        if (isEmpty()) {
            cout << "Rear: None\n";
        }
        else {
            cout << "Rear record: ";
            displayRecord(rearNode->data);
        }
    }

    int size() {
        return count;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        QueueNode* current = frontNode;

        while (current != NULL) {
            displayRecord(current->data);
            current = current->next;
        }
    }

    ~Queue() {
        while (!isEmpty()) {
            QueueNode* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

// ==========================================
// PART 2: PRIORITY QUEUE
// SORTED SINGLY LINKED LIST
// ==========================================

struct PriorityNode {
    Record data;
    PriorityNode* next;
};

class PriorityQueue {
private:
    PriorityNode* head;

public:
    PriorityQueue() {
        head = NULL;
    }

    void insert(Record r) {
        PriorityNode* newNode = new PriorityNode;
        newNode->data = r;
        newNode->next = NULL;

        if (head == NULL || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        }
        else {
            PriorityNode* current = head;

            // <= preserves arrival order for equal priorities
            while (current->next != NULL &&
                   current->next->data.priority <= r.priority) {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }

        cout << "Inserted: " << r.id
             << " | Priority: " << r.priority << "\n";
    }

    void display() {
        PriorityNode* current = head;

        if (head == NULL) {
            cout << "Priority queue is empty.\n";
            return;
        }

        while (current != NULL) {
            displayRecord(current->data);
            current = current->next;
        }
    }

    void serveAll() {
        cout << "\n--- SERVING ORDER ---\n";

        while (head != NULL) {
            PriorityNode* temp = head;

            cout << "Serving: ";
            displayRecord(temp->data);

            head = head->next;
            delete temp;
        }

        cout << "All printing requests served.\n";
    }

    ~PriorityQueue() {
        while (head != NULL) {
            PriorityNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ==========================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ==========================================

struct DequeNode {
    Record data;
    DequeNode* next;
    DequeNode* prev;
};

class Deque {
private:
    DequeNode* frontNode;
    DequeNode* rearNode;

public:
    Deque() {
        frontNode = NULL;
        rearNode = NULL;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void insertFront(Record r) {
        DequeNode* newNode = new DequeNode;
        newNode->data = r;
        newNode->prev = NULL;
        newNode->next = frontNode;

        if (isEmpty()) {
            rearNode = newNode;
        }
        else {
            frontNode->prev = newNode;
        }

        frontNode = newNode;

        cout << "Inserted at front: " << r.id << "\n";
    }

    void insertRear(Record r) {
        DequeNode* newNode = new DequeNode;
        newNode->data = r;
        newNode->next = NULL;
        newNode->prev = rearNode;

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        cout << "Inserted at rear: " << r.id << "\n";
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty!\n";
            return;
        }

        DequeNode* temp = frontNode;

        cout << "Deleted from front: " << temp->data.id << "\n";

        frontNode = frontNode->next;

        if (frontNode == NULL) {
            rearNode = NULL;
        }
        else {
            frontNode->prev = NULL;
        }

        delete temp;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty!\n";
            return;
        }

        DequeNode* temp = rearNode;

        cout << "Deleted from rear: " << temp->data.id << "\n";

        rearNode = rearNode->prev;

        if (rearNode == NULL) {
            frontNode = NULL;
        }
        else {
            rearNode->next = NULL;
        }

        delete temp;
    }

    void display() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DequeNode* current = frontNode;

        cout << "\nFRONT <-> ";

        while (current != NULL) {
            cout << current->data.id << " <-> ";
            current = current->next;
        }

        cout << "REAR\n";
    }

    ~Deque() {
        while (!isEmpty()) {
            DequeNode* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

// ==========================================
// PART 4: LINEAR AND BINARY SEARCH
// ==========================================

void linearSearch(Record records[], int n, int target) {

    int comparisons = 0;
    bool found = false;

    cout << "\nLinear Search for ID " << target << "\n";

    for (int i = 0; i < n; i++) {
        comparisons++;

        cout << "Checking: " << records[i].id << "\n";

        if (records[i].id == target) {
            cout << "Record found at index " << i << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Record not found.\n";
    }

    cout << "Total comparisons: " << comparisons << "\n";
}

// Manual bubble sort
void sortRecords(Record records[], int n) {

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (records[j].id > records[j + 1].id) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

void binarySearch(Record records[], int n, int target) {

    int low = 0;
    int high = n - 1;
    int comparisons = 0;
    bool found = false;

    cout << "\nBinary Search for ID " << target << "\n";

    while (low <= high) {

        int mid = low + (high - low) / 2;

        cout << "Low: " << low
             << " | Mid: " << mid
             << " | High: " << high << "\n";

        comparisons++;

        if (records[mid].id == target) {
            cout << "Record found at index " << mid << "\n";
            found = true;
            break;
        }
        else if (records[mid].id < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (!found) {
        cout << "Record not found.\n";
    }

    cout << "Total comparisons: " << comparisons << "\n";
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    showBanner();

    Record records[N];

    generateRecords(records);

    cout << "\nTotal records generated: " << N << "\n";

    cout << "\n--- GENERATED PRINTING RECORDS ---\n";

    for (int i = 0; i < N; i++) {
        displayRecord(records[i]);
    }

    // ======================================
    // PART 1: QUEUE
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 1: QUEUE USING LINKED LIST\n";
    cout << "========================================\n";

    Queue q;

    cout << "\nInserting all records...\n";

    for (int i = 0; i < N; i++) {
        q.enqueue(records[i]);
    }

    cout << "\nComplete Queue:\n";
    q.display();

    for (int i = 0; i < 3; i++) {

        cout << "\n--- DEQUEUE OPERATION " << i + 1 << " ---\n";

        q.dequeue();
        q.front();
        q.showRear();

        cout << "Current queue size: " << q.size() << "\n";
    }

    cout << "\nRemoving remaining records...\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    cout << "\nAttempting dequeue on empty queue:\n";
    q.dequeue();

    // ======================================
    // PART 2: PRIORITY QUEUE
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 2: PRIORITY QUEUE\n";
    cout << "========================================\n";

    PriorityQueue pq;

    for (int i = 0; i < N; i++) {
        cout << "\nInserting record " << records[i].id << "\n";

        pq.insert(records[i]);

        cout << "Current priority queue:\n";
        pq.display();
    }

    pq.serveAll();

    // ======================================
    // PART 3: DEQUE
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 3: DEQUE IMPLEMENTATION\n";
    cout << "========================================\n";

    Deque dq;

    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);
        dq.display();
    }

    Record vip;
    vip.id = RR * 100 + 99;
    vip.name = "JARVIS VIP";
    vip.document = "Urgent Printing Request";
    vip.pages = 20;
    vip.priority = 1;

    cout << "\nInserting VIP record at front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nRemoving most recently arrived original record:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nRemoving VIP record from front:\n";
    dq.deleteFront();
    dq.display();

    cout << "\nDemonstrating rear deletion:\n";
    dq.deleteRear();
    dq.display();

    // ======================================
    // PART 4: SEARCHING
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 4: LINEAR AND BINARY SEARCH\n";
    cout << "========================================\n";

    int existingID = RR * 100 + ((RR % N) + 1);
    int missingID = RR * 100;

    cout << "\nExisting Search ID: " << existingID << "\n";
    cout << "Missing Search ID: " << missingID << "\n";

    cout << "\n--- LINEAR SEARCH ---\n";

    linearSearch(records, N, existingID);
    linearSearch(records, N, missingID);

    cout << "\n--- SORTING ARRAY ---\n";

    sortRecords(records, N);

    for (int i = 0; i < N; i++) {
        cout << records[i].id << " ";
    }

    cout << "\n\n--- BINARY SEARCH ---\n";

    binarySearch(records, N, existingID);
    binarySearch(records, N, missingID);

    // ======================================
    // END PROGRAM
    // ======================================

    cout << "\n\n========================================\n";
    cout << "ASSIGNMENT 3 COMPLETED SUCCESSFULLY\n";
    cout << "========================================\n";

    return 0;
}
