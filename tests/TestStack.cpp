#include "SystemTests.h"
#include "MedicalStack.h"
#include <iostream>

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
