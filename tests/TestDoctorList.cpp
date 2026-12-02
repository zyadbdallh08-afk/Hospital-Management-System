#include "SystemTests.h"
#include "DoctorList.h"
#include <iostream>
#include <string>
#include <vector>

// Owner: Abdelrahman Roshdy Abdelsattar

namespace {

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Doctor makeDoctor(int id, const std::string& name, const std::string& specialization) {
    Doctor d;
    d.id = id;
    d.name = name;
    d.specialization = specialization;
    return d;
}

bool idsAre(const std::vector<Doctor>& v, const std::vector<int>& expected) {
    if (v.size() != expected.size()) return false;
    for (std::size_t i = 0; i < v.size(); i++)
        if (v[i].id != expected[i]) return false;
    return true;
}

void fillList(DoctorList& list) {
    list.insertDoctor(makeDoctor(1, "Dr. Ahmed", "Cardiology"));
    list.insertDoctor(makeDoctor(2, "Dr. Sara", "Neurology"));
    list.insertDoctor(makeDoctor(3, "Dr. Omar", "Pediatrics"));
    list.insertDoctor(makeDoctor(4, "Dr. Laila", "Surgery"));
    list.insertDoctor(makeDoctor(5, "Dr. Hany", "Orthopedics"));
}

} // namespace

void testDoctorList() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- DoctorList Tests ---\n";

    {
        DoctorList l;
        check(l.traverseForward().empty(), "empty list: forward is empty");
        check(l.traverseBackward().empty(), "empty list: backward is empty");
        check(!l.deleteDoctor(1), "empty list: delete returns false");
    }
    {
        DoctorList l;
        fillList(l);
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "insert: forward order is 1..5");
        check(idsAre(l.traverseBackward(), {5, 4, 3, 2, 1}), "insert: backward order is 5..1");
        check(l.traverseForward()[1].name == "Dr. Sara", "insert: doctor data stored correctly");
    }
    {
        DoctorList l;
        fillList(l);
        check(!l.insertDoctor(makeDoctor(3, "Dr. Copy", "X")), "duplicate ID is rejected");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "duplicate ID: list is unchanged");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(1), "delete head: returns true");
        check(idsAre(l.traverseForward(), {2, 3, 4, 5}), "delete head: forward is correct");
        check(idsAre(l.traverseBackward(), {5, 4, 3, 2}), "delete head: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(5), "delete tail: returns true");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4}), "delete tail: forward is correct");
        check(idsAre(l.traverseBackward(), {4, 3, 2, 1}), "delete tail: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(3), "delete middle: returns true");
        check(idsAre(l.traverseForward(), {1, 2, 4, 5}), "delete middle: forward is correct");
        check(idsAre(l.traverseBackward(), {5, 4, 2, 1}), "delete middle: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(!l.deleteDoctor(99), "delete missing ID returns false");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "delete missing ID: list is unchanged");
    }
    {
        DoctorList l;
        l.insertDoctor(makeDoctor(7, "Dr. Solo", "ER"));
        check(l.deleteDoctor(7), "single element: delete works");
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "single element: list is empty after delete");
        check(l.insertDoctor(makeDoctor(8, "Dr. New", "ER")), "reuse after empty: insert works");
        check(idsAre(l.traverseForward(), {8}) && idsAre(l.traverseBackward(), {8}), "reuse after empty: head and tail are correct");
    }
    {
        DoctorList l;
        fillList(l);
        l.initialize();
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "initialize: list is cleared");
        check(l.insertDoctor(makeDoctor(1, "Dr. Ahmed", "Cardiology")), "initialize: list works after it");
    }
    {
        DoctorList l;
        fillList(l);
        for (int id = 1; id <= 5; id++)
            l.deleteDoctor(id);
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "delete all: list is empty");
    }

    std::cout << "DoctorList result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("DoctorList", passed, failed);
}
