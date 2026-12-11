#ifndef PATIENT_QUEUE_H
#define PATIENT_QUEUE_H

// Owner: Fatma Metwally - A. Patients (Queue, FIFO)
// queueADT lists the operations; queueType keeps them in a circular dynamic array,
// linkedQueueType keeps them in linked nodes (never full). The hospital uses queueType
// for the waiting line, and the hospital map uses linkedQueueType for BFS.

#include "Models.h"
#include <cassert>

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

#endif
