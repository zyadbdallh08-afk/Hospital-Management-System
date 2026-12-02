#include "SystemTests.h"
#include "EmergencyQueue.h"
#include <iostream>
#include <string>

// Owners: Abdulaziz Abdulrahman Hassan (heap tests)
//         Abdulrahman mohamed ali     (severity-update tests)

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

void testEmergency() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Emergency Queue Tests ---\n";
    EmergencyQueue e;

    //==================== (Abdulaziz Abdulrahman Hassan) ====================
    check(e.isEmpty(), "new emergency queue is empty");
    check(!e.peek().has_value(), "peek on empty queue returns nothing");
    check(!e.removeHighestPriority().has_value(), "remove on empty queue returns nothing");

    check(e.insert(makePatient(1, "Mona"), Severity::Normal), "insert normal patient 1");
    check(e.insert(makePatient(2, "Sara"), Severity::Critical), "insert critical patient 2");
    check(e.insert(makePatient(3, "Omar"), Severity::Normal), "insert normal patient 3");
    check(e.insert(makePatient(4, "Ali"), Severity::Critical), "insert critical patient 4");
    check(!e.insert(makePatient(1, "Mona"), Severity::Critical), "duplicate ID is rejected");
    check(e.count() == 4, "count is 4");

    check(e.peek()->id == 2, "peek gives first critical patient (2)");
    check(e.count() == 4, "peek does not remove the patient");
    check(e.removeHighestPriority()->id == 2, "critical patient 2 is served first");

    check(e.insert(makePatient(5, "Hana"), Severity::Critical), "late critical patient 5 arrives");
    check(e.removeHighestPriority()->id == 4, "critical patient 4 is served next");
    check(e.removeHighestPriority()->id == 5, "late critical patient 5 passes normal patients");
    check(e.removeHighestPriority()->id == 1, "normal patient 1 is served in arrival order");
    check(e.removeHighestPriority()->id == 3, "normal patient 3 is served last");
    check(e.isEmpty(), "emergency queue is empty after removing everyone");

    //==================== (Abdulrahman mohamed ali) ====================
    e.insert(makePatient(10, "Ali"), Severity::Normal);
    e.insert(makePatient(11, "Sara"), Severity::Normal);
    e.insert(makePatient(12, "Omar"), Severity::Normal);
    e.insert(makePatient(13, "Mona"), Severity::Critical);

    check(e.findPatient(10) != -1, "findPatient finds an existing ID");
    check(e.findPatient(99) == -1, "findPatient returns -1 for a missing ID");
    check(!e.updateSeverity(99, Severity::Critical), "updateSeverity on missing ID is rejected");
    check(e.peek()->id == 13, "critical patient 13 is at the top before updates");
    check(e.updateSeverity(12, Severity::Critical), "raise patient 12 to critical");
    check(e.peek()->id == 12, "raised patient 12 (arrived earlier) is now at the top");
    check(e.updateSeverity(12, Severity::Normal), "lower patient 12 back to normal");
    check(e.peek()->id == 13, "after lowering, critical patient 13 is at the top again");
    check(e.updateSeverity(13, Severity::Normal), "lower patient 13 to normal");
    check(e.peek()->id == 10, "all normal: earliest patient 10 is at the top");
    check(e.updateSeverity(11, Severity::Normal), "same severity update is accepted");
    check(e.count() == 4, "count is unchanged after updates");
    check(e.removeHighestPriority()->id == 10, "patient 10 is served");
    check(e.removeHighestPriority()->id == 11, "patient 11 is served");
    check(e.removeHighestPriority()->id == 12, "patient 12 is served");
    check(e.removeHighestPriority()->id == 13, "patient 13 is served last");
    check(e.isEmpty(), "emergency queue is empty after severity tests");

    std::cout << "Emergency result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Emergency", passed, failed);
}
