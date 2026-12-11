#include "SystemTests.h"
#include "DoctorList.h"
#include <iostream>
#include <sstream>

// Owner: Abdelrahman Roshdy Abdelsattar

static std::string forward(const doublyLinkedList<int>& list) {
    std::ostringstream out;
    list.print(out);
    return out.str();
}

static std::string backward(const doublyLinkedList<int>& list) {
    std::ostringstream out;
    list.reversePrint(out);
    return out.str();
}

void testDoctorList() {
    section("C. Doctors - Doubly Linked List");
    doublyLinkedList<doctorType> doctors;
    check(doctors.isEmptyList(), "new list is empty");
    doctors.insert(doctorType(3, "Karim", "Fathy", "Cardiology"));
    doctors.insert(doctorType(1, "Hala", "Nabil", "Pediatrics"));
    doctors.insert(doctorType(2, "Tarek", "Saad", "Orthopedics"));
    std::cout << "  forward : ";
    doctors.print(std::cout, "  ");
    std::cout << "\n  backward: ";
    doctors.reversePrint(std::cout, "  ");
    std::cout << '\n';
    check(doctors.front().getID() == 1 && doctors.back().getID() == 3, "kept sorted by ID (front 1, back 3)");
    check(!doctors.insert(doctorType(2)), "duplicate doctor ID rejected");
    check(doctors.search(doctorType(2)) && !doctors.search(doctorType(9)), "search finds 2, not 9");

    // The four insert cases and the delete cases, checked with int keys.
    doublyLinkedList<int> list;
    list.insert(20);                            // case 1: empty list
    list.insert(10);                            // case 2: at the beginning
    list.insert(40);                            // case 3: at the end
    list.insert(30);                            // case 4: in the middle
    check(forward(list) == "10 20 30 40 " && backward(list) == "40 30 20 10 ", "insert: all 4 cases, both directions");
    check(list.length() == 4, "length = 4");

    list.deleteNode(10);                        // first node
    list.deleteNode(30);                        // middle node
    list.deleteNode(40);                        // last node
    check(forward(list) == "20 " && backward(list) == "20 ", "delete first, middle and last keep both links right");
    check(!list.deleteNode(99), "delete of a missing item fails");

    doublyLinkedList<int> copy(list);           // copy constructor makes new nodes
    copy.insert(5);
    check(list.length() == 1 && copy.length() == 2, "copied list is independent");
    list.destroy();
    check(list.isEmptyList() && !list.deleteNode(20), "destroyed list is empty");
}
