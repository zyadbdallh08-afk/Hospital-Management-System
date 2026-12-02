#include "SystemTests.h"
#include "PatientHashTable.h"
#include <iostream>
#include <string>

// Owner: Ahmed Hazem Mohamed

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool ok) {
    if (ok) { std::cout << "  [PASS] " << name << "\n"; passed++; }
    else    { std::cout << "  [FAIL] " << name << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& nid, const std::string& name, int age,
                    const std::string& gender) {
    Patient p;
    p.id = id;
    p.nationalID = nid;
    p.name = name;
    p.age = age;
    p.gender = gender;
    return p;
}

} // namespace

void testHashTable() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Hash Table Tests ---\n";

    PatientHashTable t;

    check("insert first patient", t.insertRecord(makePatient(1, "29901010101234", "Ali Hassan", 25, "Male")));
    check("count is 1", t.count() == 1);

    auto found = t.searchRecord("29901010101234");
    check("search finds Ali", found.has_value() && found->name == "Ali Hassan");
    check("search for id that is not there", !t.searchRecord("99999999999999").has_value());

    check("duplicate national id rejected", !t.insertRecord(makePatient(2, "29901010101234", "Other", 30, "Male")));
    check("count still 1", t.count() == 1);
    check("old record not changed", t.searchRecord("29901010101234")->name == "Ali Hassan");

    check("empty national id rejected", !t.insertRecord(makePatient(3, "", "No ID", 20, "Male")));

    t.insertRecord(makePatient(4, "00123456789012", "Mona", 22, "Female"));
    check("leading zero kept", t.searchRecord("00123456789012").has_value());
    check("without the zeros it is a different id", !t.searchRecord("123456789012").has_value());

    check("delete Ali", t.deleteRecord("29901010101234"));
    check("Ali not found after delete", !t.searchRecord("29901010101234").has_value());
    check("delete same id again fails", !t.deleteRecord("29901010101234"));
    check("delete id that never existed", !t.deleteRecord("55555555555555"));
    check("count is 1 after delete", t.count() == 1);

    check("insert Ali again after delete", t.insertRecord(makePatient(1, "29901010101234", "Ali Hassan", 25, "Male")));

    PatientHashTable empty;
    check("search in empty table", !empty.searchRecord("11111111111111").has_value());
    check("delete in empty table", !empty.deleteRecord("11111111111111"));
    check("empty table isEmpty", empty.isEmpty());

    PatientHashTable small(1);
    small.insertRecord(makePatient(1, "30000000000001", "A", 20, "Male"));
    small.insertRecord(makePatient(2, "30000000000002", "B", 21, "Female"));
    small.insertRecord(makePatient(3, "30000000000003", "C", 22, "Male"));

    check("3 patients in same bucket", small.count() == 3);
    check("collision find A", small.searchRecord("30000000000001")->name == "A");
    check("collision find B", small.searchRecord("30000000000002")->name == "B");
    check("collision find C", small.searchRecord("30000000000003")->name == "C");

    check("delete middle of chain", small.deleteRecord("30000000000002"));
    check("B is gone", !small.searchRecord("30000000000002").has_value());
    check("A and C still there", small.searchRecord("30000000000001").has_value() &&
                                 small.searchRecord("30000000000003").has_value());
    check("delete first of chain", small.deleteRecord("30000000000003"));
    check("delete last one left", small.deleteRecord("30000000000001"));
    check("table empty again", small.isEmpty());

    PatientHashTable many(11);
    bool allInserted = true;
    for (int i = 0; i < 200; i++) {
        std::string nid = std::to_string(10000000000000LL + i);
        if (!many.insertRecord(makePatient(i, nid, "Patient" + std::to_string(i), 20, "Male")))
            allInserted = false;
    }
    check("200 inserts work", allInserted && many.count() == 200);

    bool allFound = true;
    for (int i = 0; i < 200; i++) {
        std::string nid = std::to_string(10000000000000LL + i);
        auto p = many.searchRecord(nid);
        if (!p || p->id != i)
            allFound = false;
    }
    check("all 200 found", allFound);

    many.clear();
    check("clear works", many.isEmpty() && !many.searchRecord("10000000000000").has_value());

    std::cout << "HashTable result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("HashTable", passed, failed);
}
