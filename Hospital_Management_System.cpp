// Hospital Management System - Data Structures project, NINU 2026/2027
// All parts in one file. Build:  g++ -std=c++17 Hospital_Management_System.cpp -o hospital
// Run: ./hospital          -> runs and prints every part
//      ./hospital --menu   -> interactive system

#include <cassert>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

// ============================================================
// include/Models.h
// ============================================================
// Owner: Abdelrahman Ahmed Sayed - shared models
// personType is the base class; patientType and doctorType inherit from it
// (is-a relationship). Both redefine print() and call the base version with ::.

template <class Type>
struct nodeType {            // one node of a singly linked list (Lec 5)
    Type info;
    nodeType<Type>* link;
};

class personType {
public:
    personType(const std::string& first = "", const std::string& last = "")
        : firstName(first), lastName(last) {}
    virtual ~personType() {}

    void setName(const std::string& first, const std::string& last) {
        firstName = first;
        lastName = last;
    }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getName() const { return firstName + " " + lastName; }

    virtual void print(std::ostream& out) const { out << getName(); }

private:
    std::string firstName;   // private: derived classes use the getters
    std::string lastName;
};

class patientType : public personType {
public:
    patientType(int id = 0, const std::string& nationalID = "",
                const std::string& first = "", const std::string& last = "",
                int age = 0, char gender = 'M')
        : personType(first, last), id(id), nationalID(nationalID), age(age), gender(gender) {}

    int getID() const { return id; }
    std::string getNationalID() const { return nationalID; }
    int getAge() const { return age; }
    char getGender() const { return gender; }

    void print(std::ostream& out) const override {
        out << "#" << id << " ";
        personType::print(out);
        out << " (NID " << nationalID << ", " << age << ", " << gender << ")";
    }

    // Patients are compared by ID, so the BST and the lists can order them.
    bool operator==(const patientType& other) const { return id == other.id; }
    bool operator!=(const patientType& other) const { return id != other.id; }
    bool operator<(const patientType& other) const { return id < other.id; }
    bool operator>(const patientType& other) const { return id > other.id; }
    bool operator>=(const patientType& other) const { return id >= other.id; }

private:
    int id;
    std::string nationalID;
    int age;
    char gender;
};

class doctorType : public personType {
public:
    doctorType(int id = 0, const std::string& first = "", const std::string& last = "",
               const std::string& specialization = "")
        : personType(first, last), id(id), specialization(specialization) {}

    int getID() const { return id; }
    std::string getSpecialization() const { return specialization; }

    void print(std::ostream& out) const override {
        out << "Dr. ";
        personType::print(out);
        out << " [" << id << ", " << specialization << "]";
    }

    bool operator==(const doctorType& other) const { return id == other.id; }
    bool operator!=(const doctorType& other) const { return id != other.id; }
    bool operator<(const doctorType& other) const { return id < other.id; }
    bool operator>(const doctorType& other) const { return id > other.id; }
    bool operator>=(const doctorType& other) const { return id >= other.id; }

private:
    int id;
    std::string specialization;
};

// One operator<< works for every person because print() is virtual.
inline std::ostream& operator<<(std::ostream& out, const personType& person) {
    person.print(out);
    return out;
}

struct visitRecord {
    int patientID;
    int doctorID;
    std::string date;
    std::string diagnosis;
    std::string treatment;
};

inline std::ostream& operator<<(std::ostream& out, const visitRecord& v) {
    return out << v.date << " | Dr " << v.doctorID << " | " << v.diagnosis << " -> " << v.treatment;
}

enum severityType { NORMAL = 1, CRITICAL = 2 };

// National ID must be exactly 14 digits; age has to be realistic.
inline bool isValidPatient(const patientType& p) {
    if (p.getID() <= 0 || p.getFirstName().empty()) return false;
    if (p.getAge() < 0 || p.getAge() > 130) return false;
    std::string nid = p.getNationalID();
    if (nid.length() != 14) return false;
    for (char c : nid)
        if (c < '0' || c > '9') return false;
    return true;
}

// ============================================================
// include/PatientQueue.h
// ============================================================
// Owner: Fatma Metwally - A. Patients (Queue, FIFO)
// queueADT lists the operations; queueType keeps them in a circular dynamic array,
// linkedQueueType keeps them in linked nodes (never full). The hospital uses queueType
// for the waiting line, and the hospital map uses linkedQueueType for BFS.

template <class Type>
class queueADT {
public:
    virtual ~queueADT() {}
    virtual void initializeQueue() = 0;
    virtual bool isEmptyQueue() const = 0;
    virtual bool isFullQueue() const = 0;
    virtual Type front() const = 0;
    virtual Type back() const = 0;
    virtual bool enqueue(const Type& item) = 0;
    virtual bool dequeue(Type& item) = 0;
};

// ---------------- array implementation (circular) ----------------
template <class Type>
class queueType : public queueADT<Type> {
public:
    queueType(int queueSize = 100) {
        maxQueueSize = queueSize > 0 ? queueSize : 100;
        list = new Type[maxQueueSize];
        initializeQueue();
    }
    ~queueType() { destroyQueue(); }

    void initializeQueue() override {           // O(1)
        if (list == nullptr) list = new Type[maxQueueSize];
        queueFront = 0;
        queueRear = maxQueueSize - 1;
        count = 0;
    }

    void destroyQueue() {                       // O(1) - frees the array
        delete[] list;
        list = nullptr;                         // avoid a dangling pointer
        count = 0;
    }

    bool isEmptyQueue() const override { return count == 0; }
    bool isFullQueue() const override { return list == nullptr || count == maxQueueSize; }
    int size() const { return count; }
    int capacity() const { return maxQueueSize; }

    Type front() const override {
        assert(!isEmptyQueue());
        return list[queueFront];
    }
    Type back() const override {
        assert(!isEmptyQueue());
        return list[queueRear];
    }

    bool enqueue(const Type& item) override {   // O(1)
        if (isFullQueue()) return false;
        queueRear = (queueRear + 1) % maxQueueSize;   // wrap around: circular array
        list[queueRear] = item;
        count++;
        return true;
    }

    bool dequeue(Type& item) override {         // O(1)
        if (isEmptyQueue()) return false;
        item = list[queueFront];
        queueFront = (queueFront + 1) % maxQueueSize;
        count--;
        return true;
    }

    // Each doctor is a server and one visit takes transactionTime minutes.
    // A new patient waits until everyone already in the line has been served.
    int estimateWaitingTime(int transactionTime, int servers = 1) const {
        if (transactionTime <= 0 || servers <= 0) return 0;
        int rounds = (count + servers - 1) / servers;
        return rounds * transactionTime;
    }

private:
    int maxQueueSize;
    int count;
    int queueFront;
    int queueRear;
    Type* list;

    queueType(const queueType&);                // copying is not needed
    queueType& operator=(const queueType&);
};

// ---------------- linked implementation ----------------
template <class Type>
class linkedQueueType : public queueADT<Type> {
public:
    linkedQueueType() : queueFront(nullptr), queueRear(nullptr), count(0) {}
    ~linkedQueueType() { initializeQueue(); }

    void initializeQueue() override {           // O(n) - deletes every node
        while (queueFront != nullptr) {
            nodeType<Type>* temp = queueFront;
            queueFront = queueFront->link;
            delete temp;
        }
        queueRear = nullptr;
        count = 0;
    }

    bool isEmptyQueue() const override { return queueFront == nullptr; }
    bool isFullQueue() const override { return false; }   // full only if memory runs out
    int size() const { return count; }

    Type front() const override {
        assert(queueFront != nullptr);
        return queueFront->info;
    }
    Type back() const override {
        assert(queueRear != nullptr);
        return queueRear->info;
    }

    bool enqueue(const Type& item) override {   // O(1)
        nodeType<Type>* newNode = new nodeType<Type>;
        newNode->info = item;
        newNode->link = nullptr;
        if (queueFront == nullptr)
            queueFront = newNode;
        else
            queueRear->link = newNode;
        queueRear = newNode;
        count++;
        return true;
    }

    bool dequeue(Type& item) override {         // O(1)
        if (isEmptyQueue()) return false;
        nodeType<Type>* temp = queueFront;
        item = temp->info;
        queueFront = queueFront->link;
        if (queueFront == nullptr) queueRear = nullptr;
        delete temp;
        count--;
        return true;
    }

private:
    nodeType<Type>* queueFront;
    nodeType<Type>* queueRear;
    int count;

    linkedQueueType(const linkedQueueType&);
    linkedQueueType& operator=(const linkedQueueType&);
};

// ============================================================
// include/EmergencyQueue.h
// ============================================================
// B. Emergency patients - Priority Queue built as a binary max-heap
// stored in a dynamic array (node i -> children 2i+1 and 2i+2).
// Higher priority is served first; equal priorities keep arrival order.
//   Abdulaziz Abdulrahman Hassan : insert, removeHighest, peek, isEmpty, heapify
//   Abdulrahman mohamed ali      : findItem, updatePriority, reHeapify

template <class Type>
class priorityQueueType {
public:
    priorityQueueType(int size = 10) {
        maxSize = size > 0 ? size : 10;
        heap = new heapNode[maxSize];
        length = 0;
        arrivals = 0;
    }
    ~priorityQueueType() { delete[] heap; }

    // ---------- Abdulaziz Abdulrahman Hassan ----------
    bool isEmpty() const { return length == 0; }
    int size() const { return length; }

    // O(log n) heap repair, plus O(n) to reject an item that is already waiting.
    bool insert(const Type& item, int priority) {
        if (findItem(item) != -1) return false;
        if (length == maxSize) grow();
        heap[length].info = item;
        heap[length].priority = priority;
        heap[length].arrival = arrivals++;
        heapifyUp(length);
        length++;
        return true;
    }

    bool removeHighest(Type& item) {            // O(log n)
        if (isEmpty()) return false;
        item = heap[0].info;
        heap[0] = heap[length - 1];
        length--;
        heapifyDown(0);
        return true;
    }

    Type peek() const {                         // O(1)
        assert(!isEmpty());
        return heap[0].info;
    }

    int peekPriority() const {
        assert(!isEmpty());
        return heap[0].priority;
    }

    // ---------- Abdulrahman mohamed ali ----------
    // Sequential search (Lec 9): the heap is not sorted, so we check every slot. O(n)
    int findItem(const Type& item) const {
        for (int i = 0; i < length; i++)
            if (heap[i].info == item) return i;
        return -1;
    }

    bool updatePriority(const Type& item, int newPriority) {
        int index = findItem(item);
        if (index == -1) return false;
        heap[index].priority = newPriority;
        reHeapify(index);
        return true;
    }

private:
    struct heapNode {
        Type info;
        int priority;
        int arrival;
    };
    heapNode* heap;
    int length;
    int maxSize;
    int arrivals;

    bool higher(const heapNode& a, const heapNode& b) const {
        if (a.priority != b.priority) return a.priority > b.priority;
        return a.arrival < b.arrival;           // first come, first served
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!higher(heap[index], heap[parent])) break;
            swapNodes(index, parent);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = left + 1;
            int largest = index;
            if (left < length && higher(heap[left], heap[largest])) largest = left;
            if (right < length && higher(heap[right], heap[largest])) largest = right;
            if (largest == index) break;
            swapNodes(index, largest);
            index = largest;
        }
    }

    // After a priority change the node may need to move up or down. O(log n)
    void reHeapify(int index) {
        if (index > 0 && higher(heap[index], heap[(index - 1) / 2]))
            heapifyUp(index);
        else
            heapifyDown(index);
    }

    void swapNodes(int i, int j) {
        heapNode temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    // Dynamic array (Lec 4): allocate a bigger array, copy, free the old one.
    void grow() {
        heapNode* bigger = new heapNode[maxSize * 2];
        for (int i = 0; i < length; i++)
            bigger[i] = heap[i];
        delete[] heap;
        heap = bigger;
        maxSize *= 2;
    }

    priorityQueueType(const priorityQueueType&);
    priorityQueueType& operator=(const priorityQueueType&);
};

// ============================================================
// include/DoctorList.h
// ============================================================
// Owner: Abdelrahman Roshdy Abdelsattar - C. Doctors (Doubly Linked List)
// Every node has next and back pointers, so the list can be printed both ways.
// Items stay sorted by key (doctor ID), like the ordered list in Lec 6-7.

template <class Type>
struct dNodeType {
    Type info;
    dNodeType<Type>* next;
    dNodeType<Type>* back;
};

template <class Type>
class doublyLinkedList {
public:
    doublyLinkedList() : first(nullptr), last(nullptr), count(0) {}
    doublyLinkedList(const doublyLinkedList& other) : first(nullptr), last(nullptr), count(0) {
        copyList(other);
    }
    const doublyLinkedList& operator=(const doublyLinkedList& other) {
        if (this != &other) copyList(other);
        return *this;
    }
    ~doublyLinkedList() { destroy(); }

    void initializeList() { destroy(); }
    bool isEmptyList() const { return first == nullptr; }
    int length() const { return count; }

    void destroy() {                            // O(n)
        while (first != nullptr) {
            dNodeType<Type>* temp = first;
            first = first->next;
            delete temp;
        }
        last = nullptr;
        count = 0;
    }

    Type front() const {
        assert(first != nullptr);
        return first->info;
    }
    Type back() const {
        assert(last != nullptr);
        return last->info;
    }

    // The list is sorted, so we can stop as soon as we pass the item. O(n)
    bool search(const Type& searchItem) const {
        dNodeType<Type>* current = first;
        while (current != nullptr && current->info < searchItem)
            current = current->next;
        return current != nullptr && current->info == searchItem;
    }

    // Four cases: empty list, at the beginning, at the end, in the middle. O(n)
    bool insert(const Type& insertItem) {
        dNodeType<Type>* current = first;
        dNodeType<Type>* trailCurrent = nullptr;
        while (current != nullptr && current->info < insertItem) {
            trailCurrent = current;
            current = current->next;
        }
        if (current != nullptr && current->info == insertItem)
            return false;                       // duplicate ID

        dNodeType<Type>* newNode = new dNodeType<Type>;
        newNode->info = insertItem;
        newNode->next = current;
        newNode->back = trailCurrent;

        if (first == nullptr) {                 // case 1: empty list
            first = last = newNode;
        } else if (current == first) {          // case 2: new first node
            first->back = newNode;
            first = newNode;
        } else if (current == nullptr) {        // case 3: new last node
            trailCurrent->next = newNode;
            last = newNode;
        } else {                                // case 4: between two nodes
            trailCurrent->next = newNode;
            current->back = newNode;
        }
        count++;
        return true;
    }

    // Four cases: empty list, first node, somewhere in the list, not found. O(n)
    bool deleteNode(const Type& deleteItem) {
        if (first == nullptr) return false;     // case 1

        dNodeType<Type>* current = first;
        while (current != nullptr && current->info < deleteItem)
            current = current->next;
        if (current == nullptr || current->info != deleteItem)
            return false;                       // case 4

        if (current == first) {                 // case 2
            first = first->next;
            if (first != nullptr) first->back = nullptr;
            else last = nullptr;
        } else {                                // case 3
            current->back->next = current->next;
            if (current->next != nullptr) current->next->back = current->back;
            else last = current->back;
        }
        delete current;
        count--;
        return true;
    }

    void print(std::ostream& out, const char* separator = " ") const {          // forward
        for (dNodeType<Type>* current = first; current != nullptr; current = current->next)
            out << current->info << separator;
    }

    void reversePrint(std::ostream& out, const char* separator = " ") const {   // backward
        for (dNodeType<Type>* current = last; current != nullptr; current = current->back)
            out << current->info << separator;
    }

private:
    dNodeType<Type>* first;
    dNodeType<Type>* last;
    int count;

    void copyList(const doublyLinkedList& other) {
        destroy();
        for (dNodeType<Type>* current = other.first; current != nullptr; current = current->next) {
            dNodeType<Type>* newNode = new dNodeType<Type>;   // build forward: add at the end
            newNode->info = current->info;
            newNode->next = nullptr;
            newNode->back = last;
            if (last == nullptr) first = newNode;
            else last->next = newNode;
            last = newNode;
            count++;
        }
    }
};

// ============================================================
// include/MedicalStack.h
// ============================================================
// Owner: Zeyad abdallah gamal - D. Patient Medical History (Stack, LIFO)
// stackADT lists the operations. stackType is the array version (Lec 7) and
// linkedStackType is the linked version (Lec 8). Each patient's history is a
// linkedStackType<visitRecord>, so the newest visit is always on top.

template <class Type>
class stackADT {
public:
    virtual ~stackADT() {}
    virtual void initializeStack() = 0;
    virtual bool isEmptyStack() const = 0;
    virtual bool isFullStack() const = 0;
    virtual bool push(const Type& newItem) = 0;
    virtual Type top() const = 0;               // "peek" in the project sheet
    virtual bool pop() = 0;
};

// ---------------- array implementation ----------------
template <class Type>
class stackType : public stackADT<Type> {
public:
    stackType(int stackSize = 100) {
        maxStackSize = stackSize > 0 ? stackSize : 100;
        stackTop = 0;
        list = new Type[maxStackSize];
    }
    stackType(const stackType& other) : list(nullptr) { copyStack(other); }
    const stackType& operator=(const stackType& other) {
        if (this != &other) copyStack(other);
        return *this;
    }
    ~stackType() { delete[] list; }

    void initializeStack() override { stackTop = 0; }
    bool isEmptyStack() const override { return stackTop == 0; }
    bool isFullStack() const override { return stackTop == maxStackSize; }
    int size() const { return stackTop; }

    bool push(const Type& newItem) override {   // O(1)
        if (isFullStack()) return false;        // overflow
        list[stackTop] = newItem;
        stackTop++;
        return true;
    }

    Type top() const override {                 // O(1)
        assert(stackTop != 0);
        return list[stackTop - 1];
    }

    bool pop() override {                       // O(1)
        if (isEmptyStack()) return false;       // underflow
        stackTop--;
        return true;
    }

private:
    int maxStackSize;
    int stackTop;       // number of items; the top item is list[stackTop - 1]
    Type* list;

    void copyStack(const stackType& other) {
        delete[] list;
        maxStackSize = other.maxStackSize;
        stackTop = other.stackTop;
        list = new Type[maxStackSize];
        for (int i = 0; i < stackTop; i++)
            list[i] = other.list[i];
    }
};

// ---------------- linked implementation ----------------
template <class Type>
class linkedStackType : public stackADT<Type> {
public:
    linkedStackType() : stackTop(nullptr), count(0) {}
    linkedStackType(const linkedStackType& other) : stackTop(nullptr), count(0) { copyStack(other); }
    const linkedStackType& operator=(const linkedStackType& other) {
        if (this != &other) copyStack(other);
        return *this;
    }
    ~linkedStackType() { initializeStack(); }

    void initializeStack() override {           // O(n) - deletes every node
        while (stackTop != nullptr) {
            nodeType<Type>* temp = stackTop;
            stackTop = stackTop->link;
            delete temp;
        }
        count = 0;
    }

    bool isEmptyStack() const override { return stackTop == nullptr; }
    bool isFullStack() const override { return false; }   // only if memory runs out
    int size() const { return count; }

    bool push(const Type& newItem) override {   // O(1)
        nodeType<Type>* newNode = new nodeType<Type>;
        newNode->info = newItem;
        newNode->link = stackTop;
        stackTop = newNode;
        count++;
        return true;
    }

    Type top() const override {                 // O(1)
        assert(stackTop != nullptr);
        return stackTop->info;
    }

    bool pop() override {                       // O(1)
        if (stackTop == nullptr) return false;  // underflow
        nodeType<Type>* temp = stackTop;
        stackTop = stackTop->link;
        delete temp;
        count--;
        return true;
    }

private:
    nodeType<Type>* stackTop;
    int count;

    // Copies the nodes in the same order, so the top stays on top.
    void copyStack(const linkedStackType& other) {
        initializeStack();
        nodeType<Type>* last = nullptr;
        for (nodeType<Type>* current = other.stackTop; current != nullptr; current = current->link) {
            nodeType<Type>* newNode = new nodeType<Type>;
            newNode->info = current->info;
            newNode->link = nullptr;
            if (last == nullptr) stackTop = newNode;
            else last->link = newNode;
            last = newNode;
        }
        count = other.count;
    }
};

// The stack is passed by value, so the copy constructor makes a copy and we can
// pop it freely to print newest -> oldest without touching the real history.
template <class Type>
void printStack(linkedStackType<Type> history, std::ostream& out) {
    if (history.isEmptyStack()) {
        out << "  (no visits)\n";
        return;
    }
    int number = 1;
    while (!history.isEmptyStack()) {
        out << "  " << number++ << ". " << history.top() << '\n';
        history.pop();
    }
}

// ============================================================
// include/PatientBST.h
// ============================================================
// E. Patient Search - Binary Search Tree
// binaryTreeType has what every binary tree needs (traversals, height, counts, copy).
// bSearchTreeType inherits all of it and adds the BST rules: left < root < right.
//   Fatma tamer sobhy        : binaryTreeType (height, counts, copy, destroy), search, insert
//   Ahmed Abo Amer El-sagher : inorder / preorder / postorder traversals, deleteNode (4 cases)

template <class elemType>
struct binaryTreeNode {
    elemType info;
    binaryTreeNode<elemType>* llink;
    binaryTreeNode<elemType>* rlink;
};

template <class elemType>
class binaryTreeType {
public:
    binaryTreeType() : root(nullptr) {}
    binaryTreeType(const binaryTreeType& other) : root(nullptr) { copyTree(root, other.root); }
    const binaryTreeType& operator=(const binaryTreeType& other) {
        if (this != &other) {
            destroyTree(root);
            copyTree(root, other.root);
        }
        return *this;
    }
    virtual ~binaryTreeType() { destroyTree(root); }

    // ---------- Fatma tamer sobhy ----------
    bool isEmpty() const { return root == nullptr; }
    int treeHeight() const { return height(root); }
    int treeNodeCount() const { return nodeCount(root); }
    int treeLeavesCount() const { return leavesCount(root); }
    void destroyTree() { destroyTree(root); }

    // Each derived tree decides how these work (pure virtual -> abstract class).
    virtual elemType* search(const elemType& searchItem) const = 0;
    virtual bool insert(const elemType& insertItem) = 0;
    virtual bool deleteNode(const elemType& deleteItem) = 0;

    // ---------- Ahmed Abo Amer El-sagher ----------
    void inorderTraversal(std::ostream& out, const char* sep = " ") const { inorder(root, out, sep); }
    void preorderTraversal(std::ostream& out, const char* sep = " ") const { preorder(root, out, sep); }
    void postorderTraversal(std::ostream& out, const char* sep = " ") const { postorder(root, out, sep); }

protected:
    binaryTreeNode<elemType>* root;     // protected so the BST can use it directly

private:
    // ---------- Fatma tamer sobhy ----------
    // Height = number of nodes on the longest path from the root to a leaf (Lec 10).
    int height(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        int left = height(p->llink), right = height(p->rlink);
        return 1 + (left > right ? left : right);
    }
    int nodeCount(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        return 1 + nodeCount(p->llink) + nodeCount(p->rlink);
    }
    int leavesCount(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        if (p->llink == nullptr && p->rlink == nullptr) return 1;
        return leavesCount(p->llink) + leavesCount(p->rlink);
    }
    void destroyTree(binaryTreeNode<elemType>*& p) {      // postorder: children first
        if (p == nullptr) return;
        destroyTree(p->llink);
        destroyTree(p->rlink);
        delete p;
        p = nullptr;
    }
    void copyTree(binaryTreeNode<elemType>*& copied, binaryTreeNode<elemType>* other) {
        if (other == nullptr) {
            copied = nullptr;
            return;
        }
        copied = new binaryTreeNode<elemType>;
        copied->info = other->info;
        copyTree(copied->llink, other->llink);
        copyTree(copied->rlink, other->rlink);
    }

    // ---------- Ahmed Abo Amer El-sagher ----------
    void inorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        inorder(p->llink, out, sep);        // left, node, right
        out << p->info << sep;
        inorder(p->rlink, out, sep);
    }
    void preorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        out << p->info << sep;              // node, left, right
        preorder(p->llink, out, sep);
        preorder(p->rlink, out, sep);
    }
    void postorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        postorder(p->llink, out, sep);      // left, right, node
        postorder(p->rlink, out, sep);
        out << p->info << sep;
    }
};

template <class elemType>
class bSearchTreeType : public binaryTreeType<elemType> {
public:
    using binaryTreeType<elemType>::root;

    // ---------- Fatma tamer sobhy ----------
    // Each comparison discards one subtree: O(log n) on a balanced tree, O(n) worst case.
    elemType* search(const elemType& searchItem) const override {
        binaryTreeNode<elemType>* current = root;
        while (current != nullptr) {
            if (current->info == searchItem) return &current->info;
            current = searchItem < current->info ? current->llink : current->rlink;
        }
        return nullptr;
    }

    bool insert(const elemType& insertItem) override {
        binaryTreeNode<elemType>* current = root;
        binaryTreeNode<elemType>* trailCurrent = nullptr;
        while (current != nullptr) {
            if (current->info == insertItem) return false;    // IDs are unique
            trailCurrent = current;
            current = insertItem < current->info ? current->llink : current->rlink;
        }
        binaryTreeNode<elemType>* newNode = new binaryTreeNode<elemType>;
        newNode->info = insertItem;
        newNode->llink = newNode->rlink = nullptr;

        if (trailCurrent == nullptr) root = newNode;
        else if (insertItem < trailCurrent->info) trailCurrent->llink = newNode;
        else trailCurrent->rlink = newNode;
        return true;
    }

    // ---------- Ahmed Abo Amer El-sagher ----------
    bool deleteNode(const elemType& deleteItem) override {
        binaryTreeNode<elemType>* current = root;
        binaryTreeNode<elemType>* trailCurrent = nullptr;
        while (current != nullptr && current->info != deleteItem) {
            trailCurrent = current;
            current = deleteItem < current->info ? current->llink : current->rlink;
        }
        if (current == nullptr) return false;   // not in the tree

        if (current == root) deleteFromTree(root);
        else if (deleteItem < trailCurrent->info) deleteFromTree(trailCurrent->llink);
        else deleteFromTree(trailCurrent->rlink);
        return true;
    }

private:
    // p is the parent's link to the node, so changing p fixes the parent too.
    void deleteFromTree(binaryTreeNode<elemType>*& p) {
        binaryTreeNode<elemType>* temp = p;
        if (p->llink == nullptr && p->rlink == nullptr) {   // case 1: leaf
            p = nullptr;
        } else if (p->llink == nullptr) {                   // case 2: only right subtree
            p = p->rlink;
        } else if (p->rlink == nullptr) {                   // case 3: only left subtree
            p = p->llink;
        } else {                                            // case 4: two subtrees
            // Replace with the largest item of the left subtree (inorder predecessor).
            binaryTreeNode<elemType>* current = p->llink;
            binaryTreeNode<elemType>* trailCurrent = nullptr;
            while (current->rlink != nullptr) {
                trailCurrent = current;
                current = current->rlink;
            }
            p->info = current->info;
            if (trailCurrent == nullptr) p->llink = current->llink;
            else trailCurrent->rlink = current->llink;
            temp = current;
        }
        delete temp;
    }
};

// ============================================================
// include/PatientHashTable.h
// ============================================================
// Owner: Ahmed Hazem Mohamed - F. Patient Records (Hash Table, key = National ID)
// hashTable           : chaining (open hashing) - the table the hospital uses.
// probingHashTable    : open addressing (closed hashing) with linear or quadratic
//                       probing and tombstones for deletion (Lec 9).
// Hash function for both: h(X) = X mod HTSize, where X is the 14-digit National ID.

// What we keep for one patient: personal data + the visit history (composition).
struct patientRecord {
    patientType info;
    linkedStackType<visitRecord> history;
};

int hashNationalID(const std::string& nationalID, int tableSize);

class hashTable {
public:
    hashTable(int tableSize = 101);
    ~hashTable();

    bool insertRecord(const patientType& patient);              // O(1) average
    patientRecord* searchRecord(const std::string& nationalID); // O(1) average
    bool deleteRecord(const std::string& nationalID);           // O(1) average
    int count() const { return length; }
    bool isEmpty() const { return length == 0; }
    void print(std::ostream& out) const;                        // one line per non-empty bucket

private:
    struct hashNode {
        patientRecord record;
        hashNode* link;
    };
    hashNode** table;   // dynamic array of chain heads
    int HTSize;
    int length;

    hashTable(const hashTable&);
    hashTable& operator=(const hashTable&);
};

enum probeType { LINEAR_PROBING, QUADRATIC_PROBING };

class probingHashTable {
public:
    probingHashTable(int tableSize, probeType probe);
    ~probingHashTable();

    bool insert(const patientType& patient);
    bool search(const std::string& nationalID, patientType& found) const;
    bool remove(const std::string& nationalID);
    int lastProbes() const { return probes; }   // slots checked by the last operation
    void print(std::ostream& out) const;

private:
    enum slotStatus { EMPTY, OCCUPIED, DELETED };
    patientType* table;
    slotStatus* status;
    int HTSize;
    probeType probe;
    mutable int probes;

    int probeIndex(int t, int i) const;          // i-th slot of the probe sequence
    int findSlot(const std::string& nationalID) const;

    probingHashTable(const probingHashTable&);
    probingHashTable& operator=(const probingHashTable&);
};

// ============================================================
// include/HospitalMap.h
// ============================================================
// Owner: Ibrahim Ahmed Mohamed - hospital map (Graph, Lec 10)
// Departments are vertices and corridors are undirected edges.
// Stored as adjacency lists; BFS uses linkedQueueType (part A) and the route
// is reversed with linkedStackType (part D).

class hospitalMap {
public:
    hospitalMap(int maxDepartments = 20);
    ~hospitalMap();

    int addDepartment(const std::string& name);     // returns its vertex number
    bool addCorridor(int from, int to);             // undirected edge
    bool isEmpty() const { return gSize == 0; }
    int findDepartment(const std::string& name) const;

    void printGraph(std::ostream& out) const;            // adjacency lists
    void printAdjacencyMatrix(std::ostream& out) const;  // built as a dynamic 2D array
    void depthFirstTraversal(int start, std::ostream& out) const;
    void breadthFirstTraversal(int start, std::ostream& out) const;
    int shortestRoute(int from, int to, std::ostream& out) const;   // fewest corridors, -1 if none

private:
    int maxSize;
    int gSize;
    std::string* names;
    nodeType<int>** graph;  // graph[v] = first node of v's adjacency list

    void dft(int v, bool visited[], std::ostream& out) const;

    hospitalMap(const hospitalMap&);
    hospitalMap& operator=(const hospitalMap&);
};

// ============================================================
// include/SearchAlgorithms.h
// ============================================================
// Owner: Abdelrahman Ahmed Sayed - searching (Lec 9)
// Both functions count key comparisons, the measure used in the lecture analysis.

// Works on any list, sorted or not. Best 1, worst n, average about n/2. O(n)
template <class Type>
int seqSearch(const Type list[], int length, const Type& item, int& comparisons) {
    comparisons = 0;
    for (int loc = 0; loc < length; loc++) {
        comparisons++;
        if (list[loc] == item) return loc;
    }
    return -1;
}

// Needs a sorted list. Halves the range each time: at most about 2*log2(n) + 2. O(log n)
template <class Type>
int binarySearch(const Type list[], int length, const Type& item, int& comparisons) {
    int first = 0, last = length - 1;
    comparisons = 0;
    while (first <= last) {
        int mid = (first + last) / 2;
        comparisons++;
        if (list[mid] == item) return mid;
        comparisons++;
        if (list[mid] > item) last = mid - 1;
        else first = mid + 1;
    }
    return -1;
}

// ============================================================
// include/SystemTests.h
// ============================================================
// Owner: Abdelrahman Ahmed Sayed - testing
// Each member has one test function in tests/. main() runs all of them.

void check(bool condition, const std::string& message);
void section(const std::string& title);

void testModels();       // Abdelrahman Ahmed Sayed
void testQueue();        // Fatma Metwally
void testEmergency();    // Abdulaziz Abdulrahman Hassan + Abdulrahman mohamed ali
void testDoctorList();   // Abdelrahman Roshdy Abdelsattar
void testStack();        // Zeyad abdallah gamal
void testBST();          // Fatma tamer sobhy + Ahmed Abo Amer El-sagher
void testHashTable();    // Ahmed Hazem Mohamed
void testSearching();    // Abdelrahman Ahmed Sayed
void testHospitalMap();  // Ibrahim Ahmed Mohamed
void testIntegration();  // Ibrahim Ahmed Mohamed

int runAllTests();       // returns the number of failed checks

// ============================================================
// include/HospitalSystem.h
// ============================================================
// Owner: Ibrahim Ahmed Mohamed - integration
// hospitalSystem HAS-A queue, a priority queue, a doctor list, a BST, a hash table
// and a map (composition, Lec 3). A patient is found by ID in the BST, and the BST
// gives the National ID that opens the full record (and history) in the hash table.

class hospitalSystem {
public:
    hospitalSystem();

    bool registerPatient(const patientType& patient);      // BST + hash table
    bool deletePatient(int patientID);
    patientType* findPatient(int patientID) const;          // BST
    patientRecord* findRecord(int patientID);               // BST -> hash table

    bool joinWaitingLine(int patientID);
    bool joinEmergency(int patientID, severityType severity);
    bool updateSeverity(int patientID, severityType severity);
    bool callNextPatient(patientType& patient);             // emergency first, then the line

    bool addDoctor(const doctorType& doctor) { return doctors.insert(doctor); }
    bool removeDoctor(int doctorID) { return doctors.deleteNode(doctorType(doctorID)); }
    bool recordVisit(const visitRecord& visit);

    void loadSampleData();
    void run();                                             // interactive menu

private:
    queueType<patientType> waitingLine;
    priorityQueueType<patientType> emergency;
    doublyLinkedList<doctorType> doctors;
    bSearchTreeType<patientType> patientsByID;
    hashTable records;
    hospitalMap map;
};

// ============================================================
// src/PatientHashTable.cpp
// ============================================================
// Owner: Ahmed Hazem Mohamed

// The National ID is too big for an int, so X mod HTSize is built digit by digit:
// (a*10 + d) mod m == ((a mod m)*10 + d) mod m. Leading zeros still count.
int hashNationalID(const std::string& nationalID, int tableSize) {
    long long h = 0;
    for (char c : nationalID)
        h = (h * 10 + (c - '0')) % tableSize;
    return static_cast<int>(h);
}

// ===================== chaining =====================

hashTable::hashTable(int tableSize) {
    HTSize = tableSize > 0 ? tableSize : 101;
    length = 0;
    table = new hashNode*[HTSize];
    for (int i = 0; i < HTSize; i++)
        table[i] = nullptr;
}

hashTable::~hashTable() {
    for (int i = 0; i < HTSize; i++) {
        while (table[i] != nullptr) {
            hashNode* temp = table[i];
            table[i] = table[i]->link;
            delete temp;                        // also frees the visit history
        }
    }
    delete[] table;
}

bool hashTable::insertRecord(const patientType& patient) {
    if (searchRecord(patient.getNationalID()) != nullptr) return false;   // no duplicates
    int index = hashNationalID(patient.getNationalID(), HTSize);
    hashNode* newNode = new hashNode;
    newNode->record.info = patient;
    newNode->link = table[index];               // a collision just adds to the chain
    table[index] = newNode;
    length++;
    return true;
}

patientRecord* hashTable::searchRecord(const std::string& nationalID) {
    int index = hashNationalID(nationalID, HTSize);
    for (hashNode* current = table[index]; current != nullptr; current = current->link)
        if (current->record.info.getNationalID() == nationalID)
            return &current->record;
    return nullptr;
}

bool hashTable::deleteRecord(const std::string& nationalID) {
    int index = hashNationalID(nationalID, HTSize);
    hashNode* current = table[index];
    hashNode* trailCurrent = nullptr;
    while (current != nullptr && current->record.info.getNationalID() != nationalID) {
        trailCurrent = current;
        current = current->link;
    }
    if (current == nullptr) return false;

    if (trailCurrent == nullptr) table[index] = current->link;
    else trailCurrent->link = current->link;
    delete current;
    length--;
    return true;
}

void hashTable::print(std::ostream& out) const {
    for (int i = 0; i < HTSize; i++) {
        if (table[i] == nullptr) continue;
        out << "  HT[" << i << "]";
        for (hashNode* current = table[i]; current != nullptr; current = current->link)
            out << " -> " << current->record.info.getNationalID()
                << " (" << current->record.info.getFirstName() << ")";
        out << '\n';
    }
}

// ===================== open addressing =====================

probingHashTable::probingHashTable(int tableSize, probeType probeKind) {
    HTSize = tableSize > 0 ? tableSize : 13;
    probe = probeKind;
    probes = 0;
    table = new patientType[HTSize];
    status = new slotStatus[HTSize];
    for (int i = 0; i < HTSize; i++)
        status[i] = EMPTY;
}

probingHashTable::~probingHashTable() {
    delete[] table;
    delete[] status;
}

// Linear: t, t+1, t+2, ...   Quadratic: t, t+1, t+4, t+9, ...   (all mod HTSize)
int probingHashTable::probeIndex(int t, int i) const {
    if (probe == LINEAR_PROBING) return (t + i) % HTSize;
    return (t + i * i) % HTSize;
}

// Follows the probe sequence. A DELETED slot does not stop the search,
// otherwise keys placed after it would be "lost" (the reason for tombstones).
int probingHashTable::findSlot(const std::string& nationalID) const {
    int t = hashNationalID(nationalID, HTSize);
    probes = 0;
    for (int i = 0; i < HTSize; i++) {
        int index = probeIndex(t, i);
        probes++;
        if (status[index] == EMPTY) return -1;
        if (status[index] == OCCUPIED && table[index].getNationalID() == nationalID)
            return index;
    }
    return -1;
}

bool probingHashTable::insert(const patientType& patient) {
    if (findSlot(patient.getNationalID()) != -1) return false;
    int t = hashNationalID(patient.getNationalID(), HTSize);
    probes = 0;
    for (int i = 0; i < HTSize; i++) {
        int index = probeIndex(t, i);
        probes++;
        if (status[index] != OCCUPIED) {        // empty or tombstone can be reused
            table[index] = patient;
            status[index] = OCCUPIED;
            return true;
        }
    }
    return false;                               // no free slot reached
}

bool probingHashTable::search(const std::string& nationalID, patientType& found) const {
    int index = findSlot(nationalID);
    if (index == -1) return false;
    found = table[index];
    return true;
}

bool probingHashTable::remove(const std::string& nationalID) {
    int index = findSlot(nationalID);
    if (index == -1) return false;
    status[index] = DELETED;                    // lazy deletion
    return true;
}

void probingHashTable::print(std::ostream& out) const {
    for (int i = 0; i < HTSize; i++) {
        out << "  [" << i << "] ";
        if (status[i] == OCCUPIED) out << table[i].getNationalID();
        else if (status[i] == DELETED) out << "<deleted>";
        else out << "-";
        out << '\n';
    }
}

// ============================================================
// src/HospitalMap.cpp
// ============================================================
// Owner: Ibrahim Ahmed Mohamed

hospitalMap::hospitalMap(int maxDepartments) {
    maxSize = maxDepartments > 0 ? maxDepartments : 20;
    gSize = 0;
    names = new std::string[maxSize];
    graph = new nodeType<int>*[maxSize];
    for (int i = 0; i < maxSize; i++)
        graph[i] = nullptr;
}

hospitalMap::~hospitalMap() {
    for (int v = 0; v < gSize; v++) {
        while (graph[v] != nullptr) {
            nodeType<int>* temp = graph[v];
            graph[v] = graph[v]->link;
            delete temp;
        }
    }
    delete[] graph;
    delete[] names;
}

int hospitalMap::addDepartment(const std::string& name) {
    if (gSize == maxSize) return -1;
    names[gSize] = name;
    return gSize++;
}

int hospitalMap::findDepartment(const std::string& name) const {
    for (int v = 0; v < gSize; v++)
        if (names[v] == name) return v;
    return -1;
}

// Adds w at the end of v's list, so neighbors are visited in the order they were added.
static void addToList(nodeType<int>*& first, int w) {
    nodeType<int>* newNode = new nodeType<int>;
    newNode->info = w;
    newNode->link = nullptr;
    if (first == nullptr) {
        first = newNode;
        return;
    }
    nodeType<int>* current = first;
    while (current->link != nullptr) current = current->link;
    current->link = newNode;
}

bool hospitalMap::addCorridor(int from, int to) {
    if (from < 0 || to < 0 || from >= gSize || to >= gSize || from == to) return false;
    for (nodeType<int>* p = graph[from]; p != nullptr; p = p->link)
        if (p->info == to) return false;       // corridor already exists
    addToList(graph[from], to);
    addToList(graph[to], from);                 // undirected: both directions
    return true;
}

void hospitalMap::printGraph(std::ostream& out) const {
    for (int v = 0; v < gSize; v++) {
        out << "  " << std::left << std::setw(12) << names[v] << ":";
        for (nodeType<int>* p = graph[v]; p != nullptr; p = p->link)
            out << " " << names[p->info];
        out << '\n';
    }
}

void hospitalMap::printAdjacencyMatrix(std::ostream& out) const {
    int** matrix = new int*[gSize];             // rows and columns chosen at run time
    for (int r = 0; r < gSize; r++) {
        matrix[r] = new int[gSize];
        for (int c = 0; c < gSize; c++) matrix[r][c] = 0;
        for (nodeType<int>* p = graph[r]; p != nullptr; p = p->link) matrix[r][p->info] = 1;
    }
    for (int r = 0; r < gSize; r++) {
        out << "  ";
        for (int c = 0; c < gSize; c++) out << matrix[r][c] << ' ';
        out << '\n';
        delete[] matrix[r];
    }
    delete[] matrix;
}

void hospitalMap::dft(int v, bool visited[], std::ostream& out) const {
    visited[v] = true;
    out << names[v] << ' ';
    for (nodeType<int>* p = graph[v]; p != nullptr; p = p->link)
        if (!visited[p->info]) dft(p->info, visited, out);
}

void hospitalMap::depthFirstTraversal(int start, std::ostream& out) const {
    if (start < 0 || start >= gSize) return;
    bool* visited = new bool[gSize]();
    dft(start, visited, out);
    delete[] visited;
}

void hospitalMap::breadthFirstTraversal(int start, std::ostream& out) const {
    if (start < 0 || start >= gSize) return;
    bool* visited = new bool[gSize]();
    linkedQueueType<int> queue;
    queue.enqueue(start);
    visited[start] = true;
    int u;
    while (queue.dequeue(u)) {
        out << names[u] << ' ';
        for (nodeType<int>* p = graph[u]; p != nullptr; p = p->link) {
            if (!visited[p->info]) {
                visited[p->info] = true;
                queue.enqueue(p->info);
            }
        }
    }
    delete[] visited;
}

// BFS reaches every department in the fewest corridors, so remembering who
// discovered each vertex gives the shortest route. The stack prints it in order.
int hospitalMap::shortestRoute(int from, int to, std::ostream& out) const {
    if (from < 0 || to < 0 || from >= gSize || to >= gSize) return -1;
    int* parent = new int[gSize];
    for (int v = 0; v < gSize; v++) parent[v] = -1;
    parent[from] = from;

    linkedQueueType<int> queue;
    queue.enqueue(from);
    int u;
    while (queue.dequeue(u) && u != to) {
        for (nodeType<int>* p = graph[u]; p != nullptr; p = p->link) {
            if (parent[p->info] == -1) {
                parent[p->info] = u;
                queue.enqueue(p->info);
            }
        }
    }

    int corridors = -1;
    if (parent[to] != -1) {
        linkedStackType<int> route;
        for (int v = to; v != from; v = parent[v]) route.push(v);
        route.push(from);
        corridors = route.size() - 1;
        while (!route.isEmptyStack()) {
            out << names[route.top()] << (route.size() > 1 ? " -> " : "");
            route.pop();
        }
    }
    delete[] parent;
    return corridors;
}

// ============================================================
// src/HospitalSystem.cpp
// ============================================================
// Owner: Ibrahim Ahmed Mohamed

hospitalSystem::hospitalSystem() : waitingLine(50), emergency(10), records(101), map(10) {
    const char* departments[] = {"Reception", "Emergency", "Radiology", "Lab", "Surgery", "ICU", "Pharmacy"};
    for (const char* name : departments)
        map.addDepartment(name);
    int corridors[][2] = {{0, 1}, {0, 3}, {0, 6}, {1, 2}, {1, 4}, {2, 3}, {4, 5}, {3, 6}};
    for (auto& c : corridors)
        map.addCorridor(c[0], c[1]);
}

bool hospitalSystem::registerPatient(const patientType& patient) {
    if (!isValidPatient(patient)) return false;
    if (findPatient(patient.getID()) != nullptr) return false;
    if (!records.insertRecord(patient)) return false;           // National ID already used
    patientsByID.insert(patient);
    return true;
}

bool hospitalSystem::deletePatient(int patientID) {
    patientType* patient = findPatient(patientID);
    if (patient == nullptr) return false;
    if (emergency.findItem(*patient) != -1) return false;        // still waiting in the ER
    records.deleteRecord(patient->getNationalID());               // removes the history too
    return patientsByID.deleteNode(patientType(patientID));
}

patientType* hospitalSystem::findPatient(int patientID) const {
    return patientsByID.search(patientType(patientID));
}

patientRecord* hospitalSystem::findRecord(int patientID) {
    patientType* patient = findPatient(patientID);
    return patient == nullptr ? nullptr : records.searchRecord(patient->getNationalID());
}

bool hospitalSystem::joinWaitingLine(int patientID) {
    patientType* patient = findPatient(patientID);
    return patient != nullptr && waitingLine.enqueue(*patient);
}

bool hospitalSystem::joinEmergency(int patientID, severityType severity) {
    patientType* patient = findPatient(patientID);
    return patient != nullptr && emergency.insert(*patient, severity);
}

bool hospitalSystem::updateSeverity(int patientID, severityType severity) {
    return emergency.updatePriority(patientType(patientID), severity);
}

bool hospitalSystem::callNextPatient(patientType& patient) {
    if (emergency.removeHighest(patient)) return true;
    return waitingLine.dequeue(patient);
}

bool hospitalSystem::recordVisit(const visitRecord& visit) {
    if (!doctors.search(doctorType(visit.doctorID))) return false;
    patientRecord* record = findRecord(visit.patientID);
    if (record == nullptr) return false;
    record->history.push(visit);
    return true;
}

void hospitalSystem::loadSampleData() {
    addDoctor(doctorType(3, "Karim", "Fathy", "Cardiology"));
    addDoctor(doctorType(1, "Hala", "Nabil", "Pediatrics"));
    addDoctor(doctorType(2, "Tarek", "Saad", "Orthopedics"));
    registerPatient(patientType(50, "29801011234567", "Ahmed", "Ali", 30, 'M'));
    registerPatient(patientType(30, "29902021234567", "Mona", "Hassan", 25, 'F'));
    registerPatient(patientType(70, "30003031234567", "Omar", "Khaled", 40, 'M'));
    registerPatient(patientType(20, "30104041234567", "Sara", "Mahmoud", 19, 'F'));
}

// ---------------- interactive menu ----------------

static int readInt(const char* prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}

static std::string readWord(const char* prompt) {
    std::string word;
    std::cout << prompt;
    std::cin >> word;
    return word;
}

static std::string readLine(const char* prompt) {
    std::string line;
    std::cout << prompt;
    std::cin >> std::ws;
    std::getline(std::cin, line);
    return line;
}

void hospitalSystem::run() {
    while (true) {
        std::cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n"
                  << " 1. Register patient          9. Waiting line status\n"
                  << " 2. Find patient by ID       10. Add doctor\n"
                  << " 3. Find by National ID      11. Remove doctor\n"
                  << " 4. Delete patient           12. List doctors\n"
                  << " 5. Join waiting line        13. Record visit\n"
                  << " 6. Emergency arrival        14. Medical history\n"
                  << " 7. Update severity          15. All patients (by ID)\n"
                  << " 8. Call next patient        16. Route between departments\n"
                  << " 0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0 || std::cin.eof()) return;

        patientType patient;
        switch (choice) {
        case 1: {
            int id = readInt("Patient ID: ");
            std::string nid = readWord("National ID (14 digits): ");
            std::string first = readWord("First name: ");
            std::string last = readWord("Last name: ");
            int age = readInt("Age: ");
            char gender = readWord("Gender (M/F): ")[0];
            bool ok = registerPatient(patientType(id, nid, first, last, age, gender));
            std::cout << (ok ? "Registered.\n" : "Rejected: check the data or duplicate IDs.\n");
            break;
        }
        case 2: {
            patientType* p = findPatient(readInt("Patient ID: "));
            if (p) std::cout << *p << '\n'; else std::cout << "Not found.\n";
            break;
        }
        case 3: {
            patientRecord* r = records.searchRecord(readWord("National ID: "));
            if (r) std::cout << r->info << '\n'; else std::cout << "Not found.\n";
            break;
        }
        case 4:
            std::cout << (deletePatient(readInt("Patient ID: ")) ? "Deleted.\n"
                                                                 : "Not deleted (missing or in the ER).\n");
            break;
        case 5:
            std::cout << (joinWaitingLine(readInt("Patient ID: ")) ? "Added to the line.\n" : "Not added.\n");
            break;
        case 6: {
            int id = readInt("Patient ID: ");
            severityType s = readInt("Severity (1 Normal, 2 Critical): ") == 2 ? CRITICAL : NORMAL;
            std::cout << (joinEmergency(id, s) ? "Added to the emergency queue.\n" : "Not added.\n");
            break;
        }
        case 7: {
            int id = readInt("Patient ID: ");
            severityType s = readInt("New severity (1 Normal, 2 Critical): ") == 2 ? CRITICAL : NORMAL;
            std::cout << (updateSeverity(id, s) ? "Updated.\n" : "Not in the emergency queue.\n");
            break;
        }
        case 8:
            if (callNextPatient(patient)) std::cout << "Now serving: " << patient << '\n';
            else std::cout << "Nobody is waiting.\n";
            break;
        case 9:
            std::cout << "Waiting: " << waitingLine.size() << " | Emergency: " << emergency.size() << '\n';
            if (!waitingLine.isEmptyQueue())
                std::cout << "Front: " << waitingLine.front() << "\nBack:  " << waitingLine.back()
                          << "\nEstimated wait (15 min, 2 doctors): "
                          << waitingLine.estimateWaitingTime(15, 2) << " min\n";
            break;
        case 10: {
            int id = readInt("Doctor ID: ");
            std::string first = readWord("First name: ");
            std::string last = readWord("Last name: ");
            std::string spec = readWord("Specialization: ");
            std::cout << (addDoctor(doctorType(id, first, last, spec)) ? "Added.\n" : "Duplicate ID.\n");
            break;
        }
        case 11:
            std::cout << (removeDoctor(readInt("Doctor ID: ")) ? "Removed.\n" : "Not found.\n");
            break;
        case 12:
            std::cout << "Forward:\n";
            doctors.print(std::cout, "\n");
            std::cout << "Backward:\n";
            doctors.reversePrint(std::cout, "\n");
            break;
        case 13: {
            visitRecord v;
            v.patientID = readInt("Patient ID: ");
            v.doctorID = readInt("Doctor ID: ");
            v.date = readWord("Date (YYYY-MM-DD): ");
            v.diagnosis = readLine("Diagnosis: ");
            v.treatment = readLine("Treatment: ");
            std::cout << (recordVisit(v) ? "Visit saved.\n" : "Unknown patient or doctor.\n");
            break;
        }
        case 14: {
            patientRecord* r = findRecord(readInt("Patient ID: "));
            if (r == nullptr) { std::cout << "Not found.\n"; break; }
            printStack(r->history, std::cout);
            if (!r->history.isEmptyStack() && readInt("Remove latest visit? (1 yes / 0 no): ") == 1)
                r->history.pop();
            break;
        }
        case 15:
            patientsByID.inorderTraversal(std::cout, "\n");
            break;
        case 16: {
            std::cout << "Departments: Reception Emergency Radiology Lab Surgery ICU Pharmacy\n";
            int from = map.findDepartment(readWord("From: "));
            int to = map.findDepartment(readWord("To: "));
            int steps = map.shortestRoute(from, to, std::cout);
            if (steps < 0) std::cout << "No route (check the names)";
            std::cout << '\n';
            break;
        }
        default:
            std::cout << "Unknown choice.\n";
        }
    }
}

// ============================================================
// tests/SystemTests.cpp
// ============================================================
// Owner: Abdelrahman Ahmed Sayed

static int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    std::cout << (condition ? "  [PASS] " : "  [FAIL] ") << message << '\n';
    if (condition) passed++;
    else failed++;
}

void section(const std::string& title) {
    std::cout << "\n==================================================\n"
              << "  " << title
              << "\n==================================================\n";
}

void testModels() {
    section("Models - inheritance and overriding");
    patientType p(50, "29801011234567", "Ahmed", "Ali", 30, 'M');
    doctorType d(3, "Karim", "Fathy", "Cardiology");
    personType* people[] = {&p, &d};            // base pointers, derived objects
    for (personType* person : people)
        std::cout << "  " << *person << '\n';   // print() is virtual: right version runs

    std::ostringstream out;
    out << p;
    check(out.str() == "#50 Ahmed Ali (NID 29801011234567, 30, M)", "patient print() adds to personType::print()");
    check(p.getName() == "Ahmed Ali", "patientType inherits getName() from personType");
    check(patientType(1) < patientType(2) && patientType(7) == patientType(7), "operators compare patients by ID");
    check(isValidPatient(p), "valid patient accepted");
    check(!isValidPatient(patientType(1, "123", "X", "Y", 20)), "National ID must be 14 digits");
    check(!isValidPatient(patientType(1, "29801011234567", "X", "Y", 200)), "unrealistic age rejected");
}

void testSearching() {
    section("Searching - sequential vs binary (comparisons)");
    const int n = 1024;
    int* ids = new int[n];                      // sorted patient IDs 1..1024
    for (int i = 0; i < n; i++) ids[i] = i + 1;

    int seqComp, binComp;
    int a = seqSearch(ids, n, 1024, seqComp);
    int b = binarySearch(ids, n, 1024, binComp);
    std::cout << "  search for the last ID in " << n << " sorted IDs:\n"
              << "    sequential: " << seqComp << " comparisons\n"
              << "    binary    : " << binComp << " comparisons (bound 2*log2(n)+2 = 22)\n";
    check(a == 1023 && b == 1023, "both find the item at index 1023");
    check(seqComp == n, "sequential search worst case = n comparisons");
    check(binComp <= 22, "binary search stays within 2*log2(n)+2");

    seqSearch(ids, n, 1, seqComp);
    check(seqComp == 1, "sequential search best case = 1 comparison");
    check(binarySearch(ids, n, 5000, binComp) == -1, "binary search reports a missing ID");
    delete[] ids;
}

int runAllTests() {
    passed = failed = 0;
    testModels();
    testQueue();
    testEmergency();
    testDoctorList();
    testStack();
    testBST();
    testHashTable();
    testSearching();
    testHospitalMap();
    testIntegration();
    std::cout << "\n==================================================\n"
              << "  TOTAL: " << passed << " passed, " << failed << " failed\n"
              << "==================================================\n";
    return failed;
}

// ============================================================
// tests/TestQueue.cpp
// ============================================================
// Owner: Fatma Metwally

void testQueue() {
    section("A. Patients - Queue (FIFO)");
    queueType<patientType> line(3);
    check(line.isEmptyQueue() && !line.isFullQueue(), "new queue is empty, not full");

    line.enqueue(patientType(50, "29801011234567", "Ahmed", "Ali", 30, 'M'));
    line.enqueue(patientType(30, "29902021234567", "Mona", "Hassan", 25, 'F'));
    line.enqueue(patientType(70, "30003031234567", "Omar", "Khaled", 40, 'M'));
    std::cout << "  front: " << line.front() << "\n  back : " << line.back() << '\n';
    check(line.front().getID() == 50 && line.back().getID() == 70, "front is first in, back is last in");
    check(line.isFullQueue() && !line.enqueue(patientType(99)), "full queue rejects a 4th patient");
    check(line.size() == 3, "count = 3 waiting patients");

    std::cout << "  estimated wait, 15 min per visit, 1 doctor : " << line.estimateWaitingTime(15) << " min\n"
              << "  estimated wait, 15 min per visit, 2 doctors: " << line.estimateWaitingTime(15, 2) << " min\n";
    check(line.estimateWaitingTime(15) == 45 && line.estimateWaitingTime(15, 2) == 30, "waiting time = rounds x transaction time");

    patientType p;
    line.dequeue(p);
    check(p.getID() == 50, "dequeue serves the first patient (FIFO)");
    line.enqueue(patientType(20, "30104041234567", "Sara", "Mahmoud", 19, 'F'));   // uses the freed slot
    check(line.back().getID() == 20 && line.size() == 3, "circular array reuses the freed slot");

    std::cout << "  serving order:";
    while (line.dequeue(p)) std::cout << ' ' << p.getID();
    std::cout << '\n';
    check(line.isEmptyQueue() && !line.dequeue(p), "dequeue on empty queue fails safely");

    line.destroyQueue();
    check(line.isFullQueue(), "destroyed queue accepts nothing");
    line.initializeQueue();
    check(line.enqueue(patientType(1)) && line.size() == 1, "initializeQueue makes it usable again");

    linkedQueueType<int> linked;               // linked version: never full
    for (int i = 1; i <= 1000; i++) linked.enqueue(i);
    int first;
    linked.dequeue(first);
    check(first == 1 && linked.size() == 999 && !linked.isFullQueue(), "linked queue: FIFO and never full");
}

// ============================================================
// tests/TestEmergency.cpp
// ============================================================
// Abdulaziz Abdulrahman Hassan (insert / remove / peek) + Abdulrahman mohamed ali (update)

void testEmergency() {
    section("B. Emergency - Priority Queue (max-heap)");
    priorityQueueType<patientType> er(2);       // small on purpose, so it has to grow
    check(er.isEmpty(), "new priority queue is empty");

    er.insert(patientType(50), NORMAL);
    er.insert(patientType(30), CRITICAL);
    er.insert(patientType(70), NORMAL);
    er.insert(patientType(20), CRITICAL);
    check(er.size() == 4, "array grew past its first size (4 patients)");
    check(!er.insert(patientType(30), NORMAL), "same patient cannot be added twice");
    check(er.peek().getID() == 30 && er.peekPriority() == CRITICAL, "peek = first critical patient (#30)");

    // ---- Abdulrahman mohamed ali ----
    check(er.findItem(patientType(70)) != -1 && er.findItem(patientType(99)) == -1, "findItem: sequential search");
    check(er.updatePriority(patientType(70), CRITICAL), "#70 upgraded Normal -> Critical");
    check(er.updatePriority(patientType(30), NORMAL), "#30 downgraded Critical -> Normal");
    check(!er.updatePriority(patientType(99), CRITICAL), "unknown patient cannot be updated");

    std::cout << "  serving order:";
    patientType p;
    int order[4], k = 0;
    while (er.removeHighest(p)) {
        std::cout << " #" << p.getID();
        order[k++] = p.getID();
    }
    std::cout << '\n';
    check(order[0] == 70 && order[1] == 20 && order[2] == 50 && order[3] == 30,
          "critical first (#70 arrived before #20), then normal by arrival (#50, #30)");
    check(er.isEmpty() && !er.removeHighest(p), "remove on empty queue fails safely");
}

// ============================================================
// tests/TestDoctorList.cpp
// ============================================================
// Owner: Abdelrahman Roshdy Abdelsattar

static std::string forward(const doublyLinkedList<int>& list) {
    std::ostringstream out;
    list.print(out);
    return out.str();
}

static std::string backward(const doublyLinkedList<int>& list) {
    std::ostringstream out;
    list.reversePrint(out);
    return out.str();
}

void testDoctorList() {
    section("C. Doctors - Doubly Linked List");
    doublyLinkedList<doctorType> doctors;
    check(doctors.isEmptyList(), "new list is empty");
    doctors.insert(doctorType(3, "Karim", "Fathy", "Cardiology"));
    doctors.insert(doctorType(1, "Hala", "Nabil", "Pediatrics"));
    doctors.insert(doctorType(2, "Tarek", "Saad", "Orthopedics"));
    std::cout << "  forward : ";
    doctors.print(std::cout, "  ");
    std::cout << "\n  backward: ";
    doctors.reversePrint(std::cout, "  ");
    std::cout << '\n';
    check(doctors.front().getID() == 1 && doctors.back().getID() == 3, "kept sorted by ID (front 1, back 3)");
    check(!doctors.insert(doctorType(2)), "duplicate doctor ID rejected");
    check(doctors.search(doctorType(2)) && !doctors.search(doctorType(9)), "search finds 2, not 9");

    // The four insert cases and the delete cases, checked with int keys.
    doublyLinkedList<int> list;
    list.insert(20);                            // case 1: empty list
    list.insert(10);                            // case 2: at the beginning
    list.insert(40);                            // case 3: at the end
    list.insert(30);                            // case 4: in the middle
    check(forward(list) == "10 20 30 40 " && backward(list) == "40 30 20 10 ", "insert: all 4 cases, both directions");
    check(list.length() == 4, "length = 4");

    list.deleteNode(10);                        // first node
    list.deleteNode(30);                        // middle node
    list.deleteNode(40);                        // last node
    check(forward(list) == "20 " && backward(list) == "20 ", "delete first, middle and last keep both links right");
    check(!list.deleteNode(99), "delete of a missing item fails");

    doublyLinkedList<int> copy(list);           // copy constructor makes new nodes
    copy.insert(5);
    check(list.length() == 1 && copy.length() == 2, "copied list is independent");
    list.destroy();
    check(list.isEmptyList() && !list.deleteNode(20), "destroyed list is empty");
}

// ============================================================
// tests/TestStack.cpp
// ============================================================
// Owner: Zeyad abdallah gamal

void testStack() {
    section("D. Medical History - Stack (LIFO)");
    linkedStackType<visitRecord> history;
    check(history.isEmptyStack() && !history.pop(), "empty stack: pop fails (underflow)");

    history.push({50, 3, "2026-10-01", "Flu", "Rest and fluids"});
    history.push({50, 2, "2026-11-05", "Knee pain", "Physiotherapy"});
    history.push({50, 3, "2026-12-01", "Check-up", "None"});
    std::cout << "  history of patient #50 (newest first):\n";
    printStack(history, std::cout);
    check(history.size() == 3, "printing used a copy: all 3 visits are still there");
    check(history.top().date == "2026-12-01", "top (peek) = latest visit");

    linkedStackType<visitRecord> backup(history);   // copy constructor
    history.pop();
    check(history.top().date == "2026-11-05", "pop removes the latest visit");
    check(backup.size() == 3 && backup.top().date == "2026-12-01", "copy is a separate stack");

    stackType<int> arrayStack(2);               // array version from Lec 7
    arrayStack.push(1);
    arrayStack.push(2);
    check(arrayStack.isFullStack() && !arrayStack.push(3), "array stack: full stack rejects push (overflow)");
    check(arrayStack.top() == 2, "array stack: top is the last pushed item");
    stackType<int> other;
    other = arrayStack;                          // overloaded assignment operator
    arrayStack.pop();
    check(other.top() == 2 && arrayStack.top() == 1, "array stack: assignment makes a deep copy");

    stackADT<int>* stacks[] = {&arrayStack, new linkedStackType<int>};
    stacks[1]->push(7);                          // same interface, two implementations
    check(stacks[0]->top() == 1 && stacks[1]->top() == 7 && !stacks[1]->isFullStack(),
          "stackADT pointer works with both versions");
    delete stacks[1];
}

// ============================================================
// tests/TestBST.cpp
// ============================================================
// Fatma tamer sobhy (insert / search / tree info) + Ahmed Abo Amer El-sagher (traversals / delete)

static std::string inorderOf(const bSearchTreeType<int>& tree) {
    std::ostringstream out;
    tree.inorderTraversal(out);
    return out.str();
}

void testBST() {
    section("E. Patient Search - Binary Search Tree");
    bSearchTreeType<patientType> patients;
    int ids[] = {50, 30, 70, 20, 40, 60, 80};
    const char* names[] = {"Ahmed", "Mona", "Omar", "Sara", "Youssef", "Nour", "Laila"};
    for (int i = 0; i < 7; i++)
        patients.insert(patientType(ids[i], "2990101123450" + std::to_string(i), names[i], "Ali", 20 + i));
    std::cout << "  inorder (sorted by ID):\n";
    patients.inorderTraversal(std::cout, "\n");

    // ---- Fatma tamer sobhy ----
    patientType* found = patients.search(patientType(40));
    check(found != nullptr && found->getFirstName() == "Youssef", "search(40) returns the stored patient (Youssef)");
    check(patients.search(patientType(45)) == nullptr, "search(45) -> not found");
    check(!patients.insert(patientType(30)), "duplicate ID rejected");
    check(patients.treeNodeCount() == 7 && patients.treeLeavesCount() == 4 && patients.treeHeight() == 3,
          "7 nodes, 4 leaves, height 3");

    // ---- Ahmed Abo Amer El-sagher ----
    bSearchTreeType<int> tree;
    int keys[] = {60, 50, 70, 30, 53, 80, 35, 57, 75, 32, 40, 77, 48, 45};
    for (int k : keys) tree.insert(k);
    std::ostringstream pre, post;
    tree.preorderTraversal(pre);
    tree.postorderTraversal(post);
    std::cout << "  inorder  : " << inorderOf(tree) << "\n  preorder : " << pre.str()
              << "\n  postorder: " << post.str() << '\n';
    check(pre.str().compare(0, 9, "60 50 30 ") == 0, "preorder visits the root first");
    check(post.str().compare(post.str().size() - 3, 3, "60 ") == 0, "postorder visits the root last");

    bSearchTreeType<int> before(tree);          // copy, to compare after deleting
    tree.deleteNode(45);                        // case 1: leaf
    tree.deleteNode(40);                        // case 2: no left subtree
    tree.deleteNode(80);                        // case 3: no right subtree
    tree.deleteNode(50);                        // case 4: two subtrees
    std::cout << "  after deleting 45, 40, 80, 50: " << inorderOf(tree) << '\n';
    check(inorderOf(tree) == "30 32 35 48 53 57 60 70 75 77 ", "all 4 delete cases keep the BST order");
    check(!tree.deleteNode(99), "deleting a missing key fails");
    check(before.treeNodeCount() == 14, "copied tree was not changed");

    tree.destroyTree();
    check(tree.isEmpty() && tree.treeHeight() == 0, "destroyTree empties the tree");
}

// ============================================================
// tests/TestHashTable.cpp
// ============================================================
// Owner: Ahmed Hazem Mohamed

void testHashTable() {
    section("F. Patient Records - Hash Table");
    hashTable records(11);                      // small table so a collision happens
    patientType a(1, "29801011234567", "Ahmed", "Ali");
    patientType b(2, "29902021234567", "Mona", "Hassan");
    patientType c(3, "30003031234567", "Omar", "Khaled");
    patientType d(4, "30104041234567", "Sara", "Mahmoud");
    records.insertRecord(a);
    records.insertRecord(b);
    records.insertRecord(c);
    records.insertRecord(d);
    records.insertRecord(patientType(5, "29801011234578", "Youssef", "Adel"));   // same bucket as Ahmed
    std::cout << "  chaining, HTSize = 11, h(X) = X mod 11:\n";
    records.print(std::cout);

    check(hashNationalID("29801011234567", 11) == 29801011234567LL % 11, "h(X) equals X mod HTSize");
    check(hashNationalID("29801011234578", 11) == hashNationalID("29801011234567", 11),
          "Youssef and Ahmed are synonyms (collision) -> same chain");
    check(records.count() == 5, "5 records inserted");
    check(!records.insertRecord(a), "duplicate National ID rejected");
    patientRecord* r = records.searchRecord("30003031234567");
    check(r != nullptr && r->info.getID() == 3, "search by National ID finds Omar");
    r->history.push({3, 1, "2026-12-01", "Fever", "Paracetamol"});
    check(records.searchRecord("30003031234567")->history.size() == 1, "record keeps the visit history");
    check(records.deleteRecord("29902021234567") && records.searchRecord("29902021234567") == nullptr,
          "delete removes the record");
    check(!records.deleteRecord("00000000000000"), "deleting a missing record fails");

    // Open addressing. Keys from Lec 9: 12, 22, 32 all hash to 2 in a table of 10.
    probingHashTable linear(10, LINEAR_PROBING);
    linear.insert(patientType(12, "00000000000012"));
    linear.insert(patientType(22, "00000000000022"));
    linear.insert(patientType(32, "00000000000032"));
    check(linear.lastProbes() == 3, "linear probing: 32 checks slots 2, 3 and lands on 4");
    linear.remove("00000000000022");
    std::cout << "  linear probing after deleting 22:\n";
    linear.print(std::cout);
    patientType found;
    check(linear.search("00000000000032", found) && found.getID() == 32,
          "tombstone keeps the chain: 32 is still found after deleting 22");

    // Lec 9 example: 89, 18, 49, 58 with (t + i^2) % 10
    probingHashTable quadratic(10, QUADRATIC_PROBING);
    quadratic.insert(patientType(89, "00000000000089"));
    quadratic.insert(patientType(18, "00000000000018"));
    quadratic.insert(patientType(49, "00000000000049"));
    quadratic.insert(patientType(58, "00000000000058"));
    std::cout << "  quadratic probing with 89, 18, 49, 58:\n";
    quadratic.print(std::cout);
    check(quadratic.search("00000000000049", found) && quadratic.lastProbes() == 2, "49 goes to slot 0 (9+1)");
    check(quadratic.search("00000000000058", found) && quadratic.lastProbes() == 3, "58 goes to slot 2 (8+4)");
}

// ============================================================
// tests/TestHospitalMap.cpp
// ============================================================
// Owner: Ibrahim Ahmed Mohamed

void testHospitalMap() {
    section("Bonus - Hospital Map (Graph: BFS / DFS)");
    hospitalMap map(10);
    const char* names[] = {"Reception", "Emergency", "Radiology", "Lab", "Surgery", "ICU", "Pharmacy"};
    for (const char* n : names) map.addDepartment(n);
    int corridors[][2] = {{0, 1}, {0, 3}, {0, 6}, {1, 2}, {1, 4}, {2, 3}, {4, 5}, {3, 6}};
    for (auto& c : corridors) map.addCorridor(c[0], c[1]);

    std::cout << "  adjacency lists:\n";
    map.printGraph(std::cout);
    std::cout << "  adjacency matrix (symmetric, undirected):\n";
    map.printAdjacencyMatrix(std::cout);

    std::ostringstream dfs, bfs, route;
    map.depthFirstTraversal(0, dfs);
    map.breadthFirstTraversal(0, bfs);
    std::cout << "  DFS from Reception: " << dfs.str() << "\n  BFS from Reception: " << bfs.str() << '\n';
    check(dfs.str() == "Reception Emergency Radiology Lab Pharmacy Surgery ICU ", "DFS goes deep first");
    check(bfs.str() == "Reception Emergency Lab Pharmacy Radiology Surgery ICU ", "BFS goes level by level");

    int steps = map.shortestRoute(map.findDepartment("Pharmacy"), map.findDepartment("ICU"), route);
    std::cout << "  shortest route: " << route.str() << " (" << steps << " corridors)\n";
    check(steps == 4, "Pharmacy -> ICU takes 4 corridors");
    check(!map.addCorridor(0, 1), "duplicate corridor rejected");
}

void testIntegration() {
    section("Integration - hospitalSystem (all parts together)");
    hospitalSystem hospital;
    hospital.loadSampleData();

    check(hospital.findPatient(70) != nullptr, "registered patient found by ID (BST)");
    check(!hospital.registerPatient(patientType(50, "29801011234567", "Dup", "Dup", 30)), "duplicate ID rejected");
    check(!hospital.registerPatient(patientType(90, "29902021234567", "Dup", "NID", 30)), "duplicate National ID rejected");

    hospital.joinWaitingLine(50);
    hospital.joinWaitingLine(30);
    hospital.joinEmergency(70, NORMAL);
    hospital.updateSeverity(70, CRITICAL);
    patientType next;
    hospital.callNextPatient(next);
    check(next.getID() == 70, "emergency patient is called before the waiting line");
    hospital.callNextPatient(next);
    check(next.getID() == 50, "then the waiting line in FIFO order");

    check(hospital.recordVisit({50, 3, "2026-12-11", "Flu", "Rest"}), "visit saved (doctor 3 exists)");
    check(!hospital.recordVisit({50, 99, "2026-12-11", "Flu", "Rest"}), "visit with unknown doctor rejected");
    check(hospital.findRecord(50)->history.top().diagnosis == "Flu", "BST -> hash table -> history works");

    check(hospital.deletePatient(20) && hospital.findPatient(20) == nullptr, "delete removes the patient from BST and hash");
    check(hospital.registerPatient(patientType(20, "30104041234567", "Sara", "Mahmoud", 19, 'F')),
          "same ID and National ID can register again after delete");
}

// ============================================================
// main.cpp
// ============================================================
// Hospital Management System - Data Structures project, NINU 2026/2027
// main runs every part and prints its results. Run with --menu for the interactive system.

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--menu") {
        hospitalSystem hospital;
        hospital.loadSampleData();
        hospital.run();
        return 0;
    }
    return runAllTests() == 0 ? 0 : 1;
}
