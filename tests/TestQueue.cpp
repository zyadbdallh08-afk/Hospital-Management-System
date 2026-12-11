#include "SystemTests.h"
#include "PatientQueue.h"
#include <iostream>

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
