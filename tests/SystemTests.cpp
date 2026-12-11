#include "SystemTests.h"
#include "Models.h"
#include "SearchAlgorithms.h"
#include <iostream>
#include <sstream>

// Owner: Abdelrahman Ahmed Sayed

static int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    std::cout << (condition ? "  [PASS] " : "  [FAIL] ") << message << '\n';
    if (condition) passed++;
    else failed++;
}

void section(const std::string& title) {
    std::cout << "\n==================================================\n"
              << "  " << title
              << "\n==================================================\n";
}

void testModels() {
    section("Models - inheritance and overriding");
    patientType p(50, "29801011234567", "Ahmed", "Ali", 30, 'M');
    doctorType d(3, "Karim", "Fathy", "Cardiology");
    personType* people[] = {&p, &d};            // base pointers, derived objects
    for (personType* person : people)
        std::cout << "  " << *person << '\n';   // print() is virtual: right version runs

    std::ostringstream out;
    out << p;
    check(out.str() == "#50 Ahmed Ali (NID 29801011234567, 30, M)", "patient print() adds to personType::print()");
    check(p.getName() == "Ahmed Ali", "patientType inherits getName() from personType");
    check(patientType(1) < patientType(2) && patientType(7) == patientType(7), "operators compare patients by ID");
    check(isValidPatient(p), "valid patient accepted");
    check(!isValidPatient(patientType(1, "123", "X", "Y", 20)), "National ID must be 14 digits");
    check(!isValidPatient(patientType(1, "29801011234567", "X", "Y", 200)), "unrealistic age rejected");
}

void testSearching() {
    section("Searching - sequential vs binary (comparisons)");
    const int n = 1024;
    int* ids = new int[n];                      // sorted patient IDs 1..1024
    for (int i = 0; i < n; i++) ids[i] = i + 1;

    int seqComp, binComp;
    int a = seqSearch(ids, n, 1024, seqComp);
    int b = binarySearch(ids, n, 1024, binComp);
    std::cout << "  search for the last ID in " << n << " sorted IDs:\n"
              << "    sequential: " << seqComp << " comparisons\n"
              << "    binary    : " << binComp << " comparisons (bound 2*log2(n)+2 = 22)\n";
    check(a == 1023 && b == 1023, "both find the item at index 1023");
    check(seqComp == n, "sequential search worst case = n comparisons");
    check(binComp <= 22, "binary search stays within 2*log2(n)+2");

    seqSearch(ids, n, 1, seqComp);
    check(seqComp == 1, "sequential search best case = 1 comparison");
    check(binarySearch(ids, n, 5000, binComp) == -1, "binary search reports a missing ID");
    delete[] ids;
}

int runAllTests() {
    passed = failed = 0;
    testModels();
    testQueue();
    testEmergency();
    testDoctorList();
    testStack();
    testBST();
    testHashTable();
    testSearching();
    testHospitalMap();
    testIntegration();
    std::cout << "\n==================================================\n"
              << "  TOTAL: " << passed << " passed, " << failed << " failed\n"
              << "==================================================\n";
    return failed;
}
