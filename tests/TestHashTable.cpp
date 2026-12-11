#include "SystemTests.h"
#include "PatientHashTable.h"
#include <iostream>

// Owner: Ahmed Hazem Mohamed

void testHashTable() {
    section("F. Patient Records - Hash Table");
    hashTable records(11);                      // small table so a collision happens
    patientType a(1, "29801011234567", "Ahmed", "Ali");
    patientType b(2, "29902021234567", "Mona", "Hassan");
    patientType c(3, "30003031234567", "Omar", "Khaled");
    patientType d(4, "30104041234567", "Sara", "Mahmoud");
    records.insertRecord(a);
    records.insertRecord(b);
    records.insertRecord(c);
    records.insertRecord(d);
    records.insertRecord(patientType(5, "29801011234578", "Youssef", "Adel"));   // same bucket as Ahmed
    std::cout << "  chaining, HTSize = 11, h(X) = X mod 11:\n";
    records.print(std::cout);

    check(hashNationalID("29801011234567", 11) == 29801011234567LL % 11, "h(X) equals X mod HTSize");
    check(hashNationalID("29801011234578", 11) == hashNationalID("29801011234567", 11),
          "Youssef and Ahmed are synonyms (collision) -> same chain");
    check(records.count() == 5, "5 records inserted");
    check(!records.insertRecord(a), "duplicate National ID rejected");
    patientRecord* r = records.searchRecord("30003031234567");
    check(r != nullptr && r->info.getID() == 3, "search by National ID finds Omar");
    r->history.push({3, 1, "2026-12-01", "Fever", "Paracetamol"});
    check(records.searchRecord("30003031234567")->history.size() == 1, "record keeps the visit history");
    check(records.deleteRecord("29902021234567") && records.searchRecord("29902021234567") == nullptr,
          "delete removes the record");
    check(!records.deleteRecord("00000000000000"), "deleting a missing record fails");

    // Open addressing. Keys from Lec 9: 12, 22, 32 all hash to 2 in a table of 10.
    probingHashTable linear(10, LINEAR_PROBING);
    linear.insert(patientType(12, "00000000000012"));
    linear.insert(patientType(22, "00000000000022"));
    linear.insert(patientType(32, "00000000000032"));
    check(linear.lastProbes() == 3, "linear probing: 32 checks slots 2, 3 and lands on 4");
    linear.remove("00000000000022");
    std::cout << "  linear probing after deleting 22:\n";
    linear.print(std::cout);
    patientType found;
    check(linear.search("00000000000032", found) && found.getID() == 32,
          "tombstone keeps the chain: 32 is still found after deleting 22");

    // Lec 9 example: 89, 18, 49, 58 with (t + i^2) % 10
    probingHashTable quadratic(10, QUADRATIC_PROBING);
    quadratic.insert(patientType(89, "00000000000089"));
    quadratic.insert(patientType(18, "00000000000018"));
    quadratic.insert(patientType(49, "00000000000049"));
    quadratic.insert(patientType(58, "00000000000058"));
    std::cout << "  quadratic probing with 89, 18, 49, 58:\n";
    quadratic.print(std::cout);
    check(quadratic.search("00000000000049", found) && quadratic.lastProbes() == 2, "49 goes to slot 0 (9+1)");
    check(quadratic.search("00000000000058", found) && quadratic.lastProbes() == 3, "58 goes to slot 2 (8+4)");
}
