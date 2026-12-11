#ifndef PATIENT_HASH_TABLE_H
#define PATIENT_HASH_TABLE_H

// Owner: Ahmed Hazem Mohamed - F. Patient Records (Hash Table, key = National ID)
// hashTable           : chaining (open hashing) - the table the hospital uses.
// probingHashTable    : open addressing (closed hashing) with linear or quadratic
//                       probing and tombstones for deletion (Lec 9).
// Hash function for both: h(X) = X mod HTSize, where X is the 14-digit National ID.

#include "Models.h"
#include "MedicalStack.h"
#include <string>

// What we keep for one patient: personal data + the visit history (composition).
struct patientRecord {
    patientType info;
    linkedStackType<visitRecord> history;
};

int hashNationalID(const std::string& nationalID, int tableSize);

class hashTable {
public:
    hashTable(int tableSize = 101);
    ~hashTable();

    bool insertRecord(const patientType& patient);              // O(1) average
    patientRecord* searchRecord(const std::string& nationalID); // O(1) average
    bool deleteRecord(const std::string& nationalID);           // O(1) average
    int count() const { return length; }
    bool isEmpty() const { return length == 0; }
    void print(std::ostream& out) const;                        // one line per non-empty bucket

private:
    struct hashNode {
        patientRecord record;
        hashNode* link;
    };
    hashNode** table;   // dynamic array of chain heads
    int HTSize;
    int length;

    hashTable(const hashTable&);
    hashTable& operator=(const hashTable&);
};

enum probeType { LINEAR_PROBING, QUADRATIC_PROBING };

class probingHashTable {
public:
    probingHashTable(int tableSize, probeType probe);
    ~probingHashTable();

    bool insert(const patientType& patient);
    bool search(const std::string& nationalID, patientType& found) const;
    bool remove(const std::string& nationalID);
    int lastProbes() const { return probes; }   // slots checked by the last operation
    void print(std::ostream& out) const;

private:
    enum slotStatus { EMPTY, OCCUPIED, DELETED };
    patientType* table;
    slotStatus* status;
    int HTSize;
    probeType probe;
    mutable int probes;

    int probeIndex(int t, int i) const;          // i-th slot of the probe sequence
    int findSlot(const std::string& nationalID) const;

    probingHashTable(const probingHashTable&);
    probingHashTable& operator=(const probingHashTable&);
};

#endif
