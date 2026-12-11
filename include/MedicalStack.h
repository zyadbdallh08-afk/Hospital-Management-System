#ifndef MEDICAL_STACK_H
#define MEDICAL_STACK_H

// Owner: Zeyad abdallah gamal - D. Patient Medical History (Stack, LIFO)
// stackADT lists the operations. stackType is the array version (Lec 7) and
// linkedStackType is the linked version (Lec 8). Each patient's history is a
// linkedStackType<visitRecord>, so the newest visit is always on top.

#include "Models.h"
#include <cassert>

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

#endif
