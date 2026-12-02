#pragma once
#include "Models.h"
#include <cstddef>
#include <optional>
#include <ostream>
#include <string>

// Owner: Ahmed Hazem Mohamed
// Patient records indexed by National ID. Separate chaining with manual linked nodes.
class PatientHashTable {
public:
    explicit PatientHashTable(int bucketCount = 101);
    ~PatientHashTable();
    PatientHashTable(const PatientHashTable&) = delete;
    PatientHashTable& operator=(const PatientHashTable&) = delete;

    bool insertRecord(const Patient& patient);
    std::optional<Patient> searchRecord(const std::string& nationalID) const;
    bool deleteRecord(const std::string& nationalID);

    int count() const;
    bool isEmpty() const;
    void clear();
    void display(std::ostream& out) const;

private:
    struct HashNode {
        Patient data;
        HashNode* next;
    };

    HashNode** table_;
    int size_;
    int total_;

    int hashFunction(const std::string& nationalID) const;
    HashNode* findNode(const std::string& nationalID) const;
};
