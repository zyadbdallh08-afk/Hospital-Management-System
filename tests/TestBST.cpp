#include "SystemTests.h"
#include "PatientBST.h"
#include <iostream>
#include <string>
#include <vector>

// Owner: Ahmed Abo Amer El-sagher (tests for insert/search by Fatma tamer sobhy and delete/inorder)

namespace {


int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id) {
    Patient p;
    p.id = id;
    p.nationalID = "2990101" + std::to_string(1000000 + id);
    p.name = "Patient" + std::to_string(id);
    p.age = 30;
    p.gender = "M";
    return p;
}

std::vector<int> idsOf(const PatientBST& tree) {
    std::vector<int> ids;
    for (const Patient& p : tree.inorder())
        ids.push_back(p.id);
    return ids;
}

void fillTree(PatientBST& tree) {
    int keys[] = { 50, 30, 70, 20, 40, 60, 80, 65 };
    for (int k : keys)
        tree.insert(makePatient(k));
}

} // namespace

void testBST() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- PatientBST Tests ---\n";
    {
        PatientBST t;
        check(t.inorder().empty(), "empty tree: inorder is empty");
        check(!t.search(50).has_value(), "empty tree: search finds nothing");
        check(!t.deletePatient(50), "empty tree: delete returns false");
    }
    {
        PatientBST t;
        fillTree(t);
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 70, 80 }), "insert: inorder is ascending");
        check(!t.insert(makePatient(50)), "duplicate ID (root) is rejected");
        check(!t.insert(makePatient(65)), "duplicate ID (leaf) is rejected");
        check(idsOf(t).size() == 8, "duplicate ID: tree is unchanged");
        check(t.search(40).has_value() && t.search(40)->name == "Patient40", "search: existing ID is found with its data");
        check(!t.search(99).has_value(), "search: missing ID is not found");
    }
    {
        PatientBST t;
        fillTree(t);
        check(!t.deletePatient(99), "delete missing ID returns false");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 70, 80 }), "delete missing ID: tree is unchanged");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(20), "delete leaf: returns true");
        check(idsOf(t) == std::vector<int>({ 30, 40, 50, 60, 65, 70, 80 }), "delete leaf: inorder is correct");
        check(!t.search(20).has_value(), "delete leaf: ID is no longer found");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(60), "delete node with a right child only: returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 65, 70, 80 }), "delete node with a right child only: inorder is correct");
        check(t.search(65).has_value(), "delete node with a right child only: its child is still found");
    }
    {
        PatientBST t;
        t.insert(makePatient(10));
        t.insert(makePatient(5));
        t.insert(makePatient(3));
        check(t.deletePatient(5), "delete node with a left child only: returns true");
        check(idsOf(t) == std::vector<int>({ 3, 10 }), "delete node with a left child only: inorder is correct");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(70), "delete node with two children (70): returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 80 }), "delete node with two children (70): inorder is correct");
        check(t.deletePatient(30), "delete node with two children (30): returns true");
        check(idsOf(t) == std::vector<int>({ 20, 40, 50, 60, 65, 80 }), "delete node with two children (30): inorder is correct");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(50), "delete root: returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 60, 65, 70, 80 }), "delete root: inorder is correct");
        check(!t.search(50).has_value(), "delete root: ID is no longer found");
        check(!t.deletePatient(50), "delete the same ID twice: second call returns false");
    }
    {
        PatientBST t;
        fillTree(t);
        int order[] = { 50, 20, 80, 30, 70, 65, 40, 60 };
        for (int id : order)
            t.deletePatient(id);
        check(t.inorder().empty(), "delete all: tree is empty");
        check(t.insert(makePatient(10)), "reuse after empty: insert works");
        check(idsOf(t) == std::vector<int>({ 10 }), "reuse after empty: tree is correct");
    }
    std::cout << "PatientBST result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("BST", passed, failed);
}
