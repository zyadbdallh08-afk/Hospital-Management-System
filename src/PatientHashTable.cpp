#include "PatientHashTable.h"

// Owner: Ahmed Hazem Mohamed

PatientHashTable::PatientHashTable(int bucketCount) {
    size_ = bucketCount;
    if (size_ <= 0) size_ = 1;
    total_ = 0;
    table_ = new HashNode*[size_];
    for (int i = 0; i < size_; i++)
        table_[i] = nullptr;
}

PatientHashTable::~PatientHashTable() {
    clear();
    delete[] table_;
}

// Polynomial rolling hash over the characters (leading zeros are kept).
int PatientHashTable::hashFunction(const std::string& nationalID) const {
    unsigned long long h = 0;
    for (char c : nationalID) {
        h = h * 31 + static_cast<unsigned char>(c);
    }
    return static_cast<int>(h % static_cast<unsigned long long>(size_));
}

PatientHashTable::HashNode* PatientHashTable::findNode(const std::string& nationalID) const {
    HashNode* cur = table_[hashFunction(nationalID)];
    while (cur != nullptr) {
        if (cur->data.nationalID == nationalID)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

// Rejects an empty or duplicate National ID. New node goes to the front of its chain.
bool PatientHashTable::insertRecord(const Patient& patient) {
    if (patient.nationalID.empty())
        return false;
    if (findNode(patient.nationalID) != nullptr)
        return false;

    int index = hashFunction(patient.nationalID);
    table_[index] = new HashNode{patient, table_[index]};
    total_++;
    return true;
}

// Returns a copy of the record, or std::nullopt if it does not exist.
std::optional<Patient> PatientHashTable::searchRecord(const std::string& nationalID) const {
    const HashNode* node = findNode(nationalID);
    if (node == nullptr) return std::nullopt;
    return node->data;
}

bool PatientHashTable::deleteRecord(const std::string& nationalID) {
    int index = hashFunction(nationalID);
    HashNode* cur = table_[index];
    HashNode* prev = nullptr;

    while (cur != nullptr) {
        if (cur->data.nationalID == nationalID) {
            if (prev == nullptr)
                table_[index] = cur->next;
            else
                prev->next = cur->next;

            delete cur;
            total_--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

int PatientHashTable::count() const { return total_; }

bool PatientHashTable::isEmpty() const { return total_ == 0; }

void PatientHashTable::clear() {
    for (int i = 0; i < size_; i++) {
        HashNode* cur = table_[i];
        while (cur != nullptr) {
            HashNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
        table_[i] = nullptr;
    }
    total_ = 0;
}

void PatientHashTable::display(std::ostream& out) const {
    if (total_ == 0) {
        out << "No records\n";
        return;
    }
    for (int i = 0; i < size_; i++) {
        if (table_[i] == nullptr)
            continue;
        out << "Bucket " << i << ": ";
        for (HashNode* cur = table_[i]; cur != nullptr; cur = cur->next) {
            out << cur->data.nationalID << " (" << cur->data.name << ")";
            if (cur->next != nullptr)
                out << " -> ";
        }
        out << '\n';
    }
}
