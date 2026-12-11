#include "PatientHashTable.h"

// Owner: Ahmed Hazem Mohamed

// The National ID is too big for an int, so X mod HTSize is built digit by digit:
// (a*10 + d) mod m == ((a mod m)*10 + d) mod m. Leading zeros still count.
int hashNationalID(const std::string& nationalID, int tableSize) {
    long long h = 0;
    for (char c : nationalID)
        h = (h * 10 + (c - '0')) % tableSize;
    return static_cast<int>(h);
}

// ===================== chaining =====================

hashTable::hashTable(int tableSize) {
    HTSize = tableSize > 0 ? tableSize : 101;
    length = 0;
    table = new hashNode*[HTSize];
    for (int i = 0; i < HTSize; i++)
        table[i] = nullptr;
}

hashTable::~hashTable() {
    for (int i = 0; i < HTSize; i++) {
        while (table[i] != nullptr) {
            hashNode* temp = table[i];
            table[i] = table[i]->link;
            delete temp;                        // also frees the visit history
        }
    }
    delete[] table;
}

bool hashTable::insertRecord(const patientType& patient) {
    if (searchRecord(patient.getNationalID()) != nullptr) return false;   // no duplicates
    int index = hashNationalID(patient.getNationalID(), HTSize);
    hashNode* newNode = new hashNode;
    newNode->record.info = patient;
    newNode->link = table[index];               // a collision just adds to the chain
    table[index] = newNode;
    length++;
    return true;
}

patientRecord* hashTable::searchRecord(const std::string& nationalID) {
    int index = hashNationalID(nationalID, HTSize);
    for (hashNode* current = table[index]; current != nullptr; current = current->link)
        if (current->record.info.getNationalID() == nationalID)
            return &current->record;
    return nullptr;
}

bool hashTable::deleteRecord(const std::string& nationalID) {
    int index = hashNationalID(nationalID, HTSize);
    hashNode* current = table[index];
    hashNode* trailCurrent = nullptr;
    while (current != nullptr && current->record.info.getNationalID() != nationalID) {
        trailCurrent = current;
        current = current->link;
    }
    if (current == nullptr) return false;

    if (trailCurrent == nullptr) table[index] = current->link;
    else trailCurrent->link = current->link;
    delete current;
    length--;
    return true;
}

void hashTable::print(std::ostream& out) const {
    for (int i = 0; i < HTSize; i++) {
        if (table[i] == nullptr) continue;
        out << "  HT[" << i << "]";
        for (hashNode* current = table[i]; current != nullptr; current = current->link)
            out << " -> " << current->record.info.getNationalID()
                << " (" << current->record.info.getFirstName() << ")";
        out << '\n';
    }
}

// ===================== open addressing =====================

probingHashTable::probingHashTable(int tableSize, probeType probeKind) {
    HTSize = tableSize > 0 ? tableSize : 13;
    probe = probeKind;
    probes = 0;
    table = new patientType[HTSize];
    status = new slotStatus[HTSize];
    for (int i = 0; i < HTSize; i++)
        status[i] = EMPTY;
}

probingHashTable::~probingHashTable() {
    delete[] table;
    delete[] status;
}

// Linear: t, t+1, t+2, ...   Quadratic: t, t+1, t+4, t+9, ...   (all mod HTSize)
int probingHashTable::probeIndex(int t, int i) const {
    if (probe == LINEAR_PROBING) return (t + i) % HTSize;
    return (t + i * i) % HTSize;
}

// Follows the probe sequence. A DELETED slot does not stop the search,
// otherwise keys placed after it would be "lost" (the reason for tombstones).
int probingHashTable::findSlot(const std::string& nationalID) const {
    int t = hashNationalID(nationalID, HTSize);
    probes = 0;
    for (int i = 0; i < HTSize; i++) {
        int index = probeIndex(t, i);
        probes++;
        if (status[index] == EMPTY) return -1;
        if (status[index] == OCCUPIED && table[index].getNationalID() == nationalID)
            return index;
    }
    return -1;
}

bool probingHashTable::insert(const patientType& patient) {
    if (findSlot(patient.getNationalID()) != -1) return false;
    int t = hashNationalID(patient.getNationalID(), HTSize);
    probes = 0;
    for (int i = 0; i < HTSize; i++) {
        int index = probeIndex(t, i);
        probes++;
        if (status[index] != OCCUPIED) {        // empty or tombstone can be reused
            table[index] = patient;
            status[index] = OCCUPIED;
            return true;
        }
    }
    return false;                               // no free slot reached
}

bool probingHashTable::search(const std::string& nationalID, patientType& found) const {
    int index = findSlot(nationalID);
    if (index == -1) return false;
    found = table[index];
    return true;
}

bool probingHashTable::remove(const std::string& nationalID) {
    int index = findSlot(nationalID);
    if (index == -1) return false;
    status[index] = DELETED;                    // lazy deletion
    return true;
}

void probingHashTable::print(std::ostream& out) const {
    for (int i = 0; i < HTSize; i++) {
        out << "  [" << i << "] ";
        if (status[i] == OCCUPIED) out << table[i].getNationalID();
        else if (status[i] == DELETED) out << "<deleted>";
        else out << "-";
        out << '\n';
    }
}
