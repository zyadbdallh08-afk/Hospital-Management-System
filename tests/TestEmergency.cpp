#include "SystemTests.h"
#include "EmergencyQueue.h"
#include <iostream>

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
