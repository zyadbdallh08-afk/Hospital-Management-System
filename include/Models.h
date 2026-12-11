#ifndef MODELS_H
#define MODELS_H

// Owner: Abdelrahman Ahmed Sayed - shared models
// personType is the base class; patientType and doctorType inherit from it
// (is-a relationship). Both redefine print() and call the base version with ::.

#include <iostream>
#include <string>

template <class Type>
struct nodeType {            // one node of a singly linked list (Lec 5)
    Type info;
    nodeType<Type>* link;
};

class personType {
public:
    personType(const std::string& first = "", const std::string& last = "")
        : firstName(first), lastName(last) {}
    virtual ~personType() {}

    void setName(const std::string& first, const std::string& last) {
        firstName = first;
        lastName = last;
    }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getName() const { return firstName + " " + lastName; }

    virtual void print(std::ostream& out) const { out << getName(); }

private:
    std::string firstName;   // private: derived classes use the getters
    std::string lastName;
};

class patientType : public personType {
public:
    patientType(int id = 0, const std::string& nationalID = "",
                const std::string& first = "", const std::string& last = "",
                int age = 0, char gender = 'M')
        : personType(first, last), id(id), nationalID(nationalID), age(age), gender(gender) {}

    int getID() const { return id; }
    std::string getNationalID() const { return nationalID; }
    int getAge() const { return age; }
    char getGender() const { return gender; }

    void print(std::ostream& out) const override {
        out << "#" << id << " ";
        personType::print(out);
        out << " (NID " << nationalID << ", " << age << ", " << gender << ")";
    }

    // Patients are compared by ID, so the BST and the lists can order them.
    bool operator==(const patientType& other) const { return id == other.id; }
    bool operator!=(const patientType& other) const { return id != other.id; }
    bool operator<(const patientType& other) const { return id < other.id; }
    bool operator>(const patientType& other) const { return id > other.id; }
    bool operator>=(const patientType& other) const { return id >= other.id; }

private:
    int id;
    std::string nationalID;
    int age;
    char gender;
};

class doctorType : public personType {
public:
    doctorType(int id = 0, const std::string& first = "", const std::string& last = "",
               const std::string& specialization = "")
        : personType(first, last), id(id), specialization(specialization) {}

    int getID() const { return id; }
    std::string getSpecialization() const { return specialization; }

    void print(std::ostream& out) const override {
        out << "Dr. ";
        personType::print(out);
        out << " [" << id << ", " << specialization << "]";
    }

    bool operator==(const doctorType& other) const { return id == other.id; }
    bool operator!=(const doctorType& other) const { return id != other.id; }
    bool operator<(const doctorType& other) const { return id < other.id; }
    bool operator>(const doctorType& other) const { return id > other.id; }
    bool operator>=(const doctorType& other) const { return id >= other.id; }

private:
    int id;
    std::string specialization;
};

// One operator<< works for every person because print() is virtual.
inline std::ostream& operator<<(std::ostream& out, const personType& person) {
    person.print(out);
    return out;
}

struct visitRecord {
    int patientID;
    int doctorID;
    std::string date;
    std::string diagnosis;
    std::string treatment;
};

inline std::ostream& operator<<(std::ostream& out, const visitRecord& v) {
    return out << v.date << " | Dr " << v.doctorID << " | " << v.diagnosis << " -> " << v.treatment;
}

enum severityType { NORMAL = 1, CRITICAL = 2 };

// National ID must be exactly 14 digits; age has to be realistic.
inline bool isValidPatient(const patientType& p) {
    if (p.getID() <= 0 || p.getFirstName().empty()) return false;
    if (p.getAge() < 0 || p.getAge() > 130) return false;
    std::string nid = p.getNationalID();
    if (nid.length() != 14) return false;
    for (char c : nid)
        if (c < '0' || c > '9') return false;
    return true;
}

#endif
