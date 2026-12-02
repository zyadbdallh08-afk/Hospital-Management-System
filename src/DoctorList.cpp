#include "DoctorList.h"

// Owner: Abdelrahman Roshdy Abdelsattar
// Doctors are kept in a manual doubly linked list (head_ / tail_, next / prev).

DoctorList::~DoctorList() {
    initialize();
}

// Deletes every node and resets head_ and tail_.
void DoctorList::initialize() {
    Node* current = head_;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head_ = tail_ = nullptr;
}

// Rejects a duplicate doctor ID, otherwise appends at the tail.
bool DoctorList::insertDoctor(const Doctor& doctor) {
    Node* current = head_;
    while (current != nullptr) {
        if (current->doctor.id == doctor.id)
            return false;
        current = current->next;
    }

    Node* node = new Node;
    node->doctor = doctor;

    if (head_ == nullptr) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        node->prev = tail_;
        tail_ = node;
    }
    return true;
}

// Four cases: only node, head, tail, middle. Pointers are fixed before delete.
bool DoctorList::deleteDoctor(int doctorID) {
    Node* node = head_;
    while (node != nullptr && node->doctor.id != doctorID) {
        node = node->next;
    }
    if (node == nullptr)
        return false;

    if (node == head_) {
        if (node == tail_) {
            head_ = tail_ = nullptr;
        } else {
            head_ = head_->next;
            head_->prev = nullptr;
        }
    } else if (node == tail_) {
        tail_ = tail_->prev;
        tail_->next = nullptr;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    delete node;
    return true;
}

std::vector<Doctor> DoctorList::traverseForward() const {
    std::vector<Doctor> result;
    for (Node* current = head_; current != nullptr; current = current->next)
        result.push_back(current->doctor);
    return result;
}

std::vector<Doctor> DoctorList::traverseBackward() const {
    std::vector<Doctor> result;
    for (Node* current = tail_; current != nullptr; current = current->prev)
        result.push_back(current->doctor);
    return result;
}
