#ifndef DOCTOR_LIST_H
#define DOCTOR_LIST_H

// Owner: Abdelrahman Roshdy Abdelsattar - C. Doctors (Doubly Linked List)
// Every node has next and back pointers, so the list can be printed both ways.
// Items stay sorted by key (doctor ID), like the ordered list in Lec 6-7.

#include "Models.h"
#include <cassert>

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

#endif
