#include "SystemTests.h"
#include "HospitalSystem.h"
#include <iostream>
#include <sstream>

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
