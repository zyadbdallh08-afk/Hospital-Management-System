#include "SystemTests.h"
#include "HospitalSystem.h"
#include "Validation.h"
#include <iostream>
#include <vector>

// Owner: Abdelrahman Ahmed Sayed (shared models / QA)
// Validation + integration tests, and the final summary of every section.

namespace {

struct SectionResult {
    std::string section;
    int passed;
    int failed;
};

std::vector<SectionResult> results;

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& nationalID, const std::string& name) {
    Patient p;
    p.id = id;
    p.nationalID = nationalID;
    p.name = name;
    p.age = 30;
    p.gender = "M";
    return p;
}

} // namespace

void recordResult(const std::string& section, int sectionPassed, int sectionFailed) {
    results.push_back({section, sectionPassed, sectionFailed});
}

void testIntegration() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Validation & Integration Tests ---\n";

    // Validation rules
    check(isValidPatient(makePatient(1, "29901010101234", "Ali")), "valid patient is accepted");
    check(!isValidPatient(makePatient(0, "29901010101234", "Ali")), "patient ID 0 is rejected");
    check(!isValidPatient(makePatient(1, "2990101010123", "Ali")), "13-digit National ID is rejected");
    check(!isValidPatient(makePatient(1, "2990101010123A", "Ali")), "non-digit National ID is rejected");
    check(!isValidPatient(makePatient(1, "29901010101234", "")), "empty name is rejected");
    check(isValidPatient(makePatient(1, "00101010101234", "Ali")), "leading zeros are allowed");

    // Registration keeps the BST (by ID) and the hash table (by National ID) in sync.
    HospitalSystem hs;
    check(hs.registerPatient(makePatient(10, "29901010101234", "Ali")), "register patient 10");
    check(hs.registerPatient(makePatient(20, "29901010105678", "Sara")), "register patient 20");
    check(!hs.registerPatient(makePatient(10, "29901010109999", "Copy")), "duplicate patient ID is rejected");
    check(!hs.registerPatient(makePatient(30, "29901010101234", "Copy")), "duplicate National ID is rejected");
    check(!hs.registerPatient(makePatient(40, "123", "Bad")), "invalid patient is rejected");

    check(hs.deletePatient(10), "delete patient 10");
    check(!hs.deletePatient(10), "deleting the same patient twice is rejected");
    check(!hs.deletePatient(999), "deleting a missing patient is rejected");
    check(hs.registerPatient(makePatient(10, "29901010101234", "Ali")),
          "after delete, the same ID and National ID can register again (both indexes cleaned)");
    check(!hs.registerPatient(makePatient(50, "29901010105678", "Copy")),
          "National ID of patient 20 is still indexed");

    std::cout << "Integration result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Integration", passed, failed);
}

int runSystemTests() {
    results.clear();
    testQueue();
    testEmergency();
    testDoctorList();
    testStack();
    testBST();
    testHashTable();
    testIntegration();

    int totalPassed = 0, totalFailed = 0;
    std::cout << "\n========== TEST SUMMARY ==========\n";
    for (const auto& r : results) {
        std::cout << "  " << r.section << ": " << r.passed << " passed, " << r.failed << " failed\n";
        totalPassed += r.passed;
        totalFailed += r.failed;
    }
    std::cout << "  TOTAL: " << totalPassed << " passed, " << totalFailed << " failed\n";
    std::cout << "==================================\n";
    return totalFailed;
}
