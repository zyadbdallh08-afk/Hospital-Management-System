#include "SystemTests.h"
#include "MedicalStack.h"
#include <iostream>
#include <map>
#include <string>

// Owner: Zeyad abdallah gamal
// Tests: LIFO order, empty pop/peek, independent history per patient, copies.

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        passed++;
        std::cout << "  PASS: " << name << '\n';
    } else {
        failed++;
        std::cout << "  FAIL: " << name << '\n';
    }
}

VisitRecord makeVisit(int patientID, int doctorID, const std::string& date,
                      const std::string& diagnosis) {
    return VisitRecord{patientID, doctorID, date, diagnosis, "Treatment for " + diagnosis};
}

} // namespace

void testStack() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Stack (Medical History) Tests ---\n";

    // 1) Empty stack
    MedicalStack empty;
    check(empty.isEmpty(), "new stack is empty");
    check(empty.size() == 0, "new stack has size 0");
    check(!empty.peek().has_value(), "peek on empty stack returns nullopt");
    check(!empty.pop().has_value(), "pop on empty stack returns nullopt");
    check(empty.isEmpty(), "stack is still empty after failed pop");

    // 2) Two visits: the last visit comes out first (LIFO)
    MedicalStack history;
    history.push(makeVisit(1, 10, "2026-11-01", "Flu"));
    history.push(makeVisit(1, 11, "2026-11-20", "Back pain"));
    check(!history.isEmpty(), "stack is not empty after two pushes");
    check(history.size() == 2, "size is 2 after two pushes");

    auto top = history.peek();
    check(top.has_value() && top->diagnosis == "Back pain", "peek shows the latest visit");
    check(history.size() == 2, "peek does not remove anything");

    auto first = history.pop();
    check(first.has_value() && first->date == "2026-11-20", "first pop returns the latest visit");
    auto second = history.pop();
    check(second.has_value() && second->date == "2026-11-01", "second pop returns the older visit");
    check(history.isEmpty(), "stack is empty after popping everything");
    check(!history.pop().has_value(), "extra pop returns nullopt");

    // 3) Every patient has an independent history (same idea as histories_ in HospitalSystem)
    std::map<int, MedicalStack> histories;
    histories[1].push(makeVisit(1, 10, "2026-11-02", "Cold"));
    histories[2].push(makeVisit(2, 12, "2026-11-03", "Fracture"));
    histories[2].push(makeVisit(2, 12, "2026-11-10", "Follow-up"));
    check(histories[1].size() == 1, "patient 1 has 1 visit");
    check(histories[2].size() == 2, "patient 2 has 2 visits");
    histories[2].pop();
    check(histories[1].peek()->diagnosis == "Cold", "popping patient 2 does not touch patient 1");
    check(histories[2].peek()->diagnosis == "Fracture", "patient 2 top is now the older visit");

    // 4) A copy is a separate stack with the same order
    MedicalStack original;
    original.push(makeVisit(3, 10, "2026-10-01", "A"));
    original.push(makeVisit(3, 10, "2026-10-02", "B"));
    MedicalStack copy = original;
    copy.pop();
    check(original.size() == 2, "changing the copy does not change the original");
    check(original.peek()->diagnosis == "B", "original keeps its top after copy");
    check(copy.peek()->diagnosis == "A", "copy keeps the same order");

    // 5) clear() frees everything and the stack is usable again
    original.clear();
    check(original.isEmpty() && original.size() == 0, "clear empties the stack");
    original.push(makeVisit(3, 10, "2026-12-01", "C"));
    check(original.peek()->diagnosis == "C", "stack works again after clear");

    std::cout << "Stack result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Stack", passed, failed);
}
