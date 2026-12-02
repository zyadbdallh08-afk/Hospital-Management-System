#pragma once
#include "Models.h"
#include <optional>
#include <ostream>

// Owner: Zeyad abdallah gamal
// Medical history of ONE patient, stored as a stack (LIFO).
// The newest visit is always on top, so it is the first one we see.
// Built on a singly linked list: the head of the list is the top of the stack.
class MedicalStack {
public:
    MedicalStack() = default;
    ~MedicalStack();

    // The system keeps one stack per patient inside a std::map,
    // so the stack has to be safely copyable and movable.
    MedicalStack(const MedicalStack& other);
    MedicalStack& operator=(const MedicalStack& other);
    MedicalStack(MedicalStack&& other) noexcept;
    MedicalStack& operator=(MedicalStack&& other) noexcept;

    void push(const VisitRecord& record);
    std::optional<VisitRecord> pop();
    std::optional<VisitRecord> peek() const;
    bool isEmpty() const;

    int size() const;
    void clear();
    void print(std::ostream& out) const;   // newest visit first, does not change the stack

private:
    struct Node {
        VisitRecord record;
        Node* next;
    };

    Node* top_ = nullptr;
    int count_ = 0;

    void copyFrom(const MedicalStack& other);
};
