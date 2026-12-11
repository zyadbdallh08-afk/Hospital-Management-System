#ifndef EMERGENCY_QUEUE_H
#define EMERGENCY_QUEUE_H

// B. Emergency patients - Priority Queue built as a binary max-heap
// stored in a dynamic array (node i -> children 2i+1 and 2i+2).
// Higher priority is served first; equal priorities keep arrival order.
//   Abdulaziz Abdulrahman Hassan : insert, removeHighest, peek, isEmpty, heapify
//   Abdulrahman mohamed ali      : findItem, updatePriority, reHeapify

#include "Models.h"
#include <cassert>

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

#endif
