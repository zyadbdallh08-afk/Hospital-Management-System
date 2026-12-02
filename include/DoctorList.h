#pragma once
#include "Models.h"
#include <vector>

// Owner: Abdelrahman Roshdy Abdelsattar
class DoctorList {
public:
    DoctorList() = default;
    ~DoctorList();
    DoctorList(const DoctorList&) = delete;
    DoctorList& operator=(const DoctorList&) = delete;
    void initialize();
    bool insertDoctor(const Doctor& doctor);
    bool deleteDoctor(int doctorID);
    std::vector<Doctor> traverseForward() const;
    std::vector<Doctor> traverseBackward() const;
private:
    struct Node { Doctor doctor; Node* prev = nullptr; Node* next = nullptr; };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
};
