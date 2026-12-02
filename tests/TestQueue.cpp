#include "SystemTests.h"
#include "PatientQueue.h"
#include <iostream>
#include <string>

// Owner: Fatma Metwally
// Tests: FIFO, empty, full, wrap-around, front/back, count, waiting estimate, destroy/reinitialize.

namespace {

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& name) {
    Patient p;
    p.id = id;
    p.nationalID = "2990000000" + std::to_string(id);
    p.name = name;
    p.age = 20 + id;
    p.gender = "F";
    return p;
}

} // namespace

void testQueue() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Queue Tests ---\n";
    PatientQueue q;
    q.initialize(3);

    check(q.isEmpty(), "new queue is empty");
    check(!q.isFull(), "new queue is not full");
    check(q.count() == 0, "count is 0 at start");
    check(!q.dequeue().has_value(), "dequeue on empty queue returns nothing");
    check(!q.front().has_value(), "front on empty queue returns nothing");
    check(!q.back().has_value(), "back on empty queue returns nothing");
    check(q.enqueue(makePatient(1, "Ali")), "enqueue patient 1");
    check(q.enqueue(makePatient(2, "Sara")), "enqueue patient 2");
    check(q.enqueue(makePatient(3, "Omar")), "enqueue patient 3");
    check(q.count() == 3, "count is 3 after three enqueues");
    check(q.front()->id == 1, "front is the first patient (1)");
    check(q.back()->id == 3, "back is the last patient (3)");

    check(q.isFull(), "queue is full");
    check(!q.enqueue(makePatient(4, "Mona")), "enqueue on full queue is rejected");
    check(q.count() == 3, "count is still 3 after rejected enqueue");

    check(q.estimateWaitingTime(5) == 15, "waiting time = 15 for 3 patients x 5 min");

    check(q.dequeue()->id == 1, "dequeue gives patient 1 first");
    check(q.dequeue()->id == 2, "dequeue gives patient 2 second");
    check(q.count() == 1, "count is 1 after two dequeues");
    check(q.estimateWaitingTime(5) == 5, "waiting time = 5 for 1 patient");

    check(q.enqueue(makePatient(4, "Mona")), "enqueue patient 4 (wrap-around)");
    check(q.enqueue(makePatient(5, "Hana")), "enqueue patient 5 (wrap-around)");
    check(q.isFull(), "queue is full again after wrap-around");
    check(q.back()->id == 5, "back is patient 5 after wrap-around");
    check(q.dequeue()->id == 3, "FIFO still correct: patient 3");
    check(q.dequeue()->id == 4, "FIFO still correct: patient 4");
    check(q.dequeue()->id == 5, "FIFO still correct: patient 5");
    check(q.isEmpty(), "queue is empty after removing everyone");
    check(q.estimateWaitingTime(5) == 0, "waiting time = 0 for empty queue");

    q.enqueue(makePatient(6, "Nour"));
    q.destroy();
    check(q.isEmpty(), "queue is empty after destroy");
    check(!q.enqueue(makePatient(7, "Test")), "enqueue after destroy is rejected");
    q.initialize(2);
    check(q.enqueue(makePatient(8, "Yara")), "enqueue works after re-initialize");
    check(q.front()->name == "Yara", "front data is correct after re-initialize");

    std::cout << "Queue result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Queue", passed, failed);
}
