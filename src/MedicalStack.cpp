#include "MedicalStack.h"

// Owner: Zeyad abdallah gamal

MedicalStack::~MedicalStack() {
    clear();
}

MedicalStack::MedicalStack(const MedicalStack& other) {
    copyFrom(other);
}

MedicalStack& MedicalStack::operator=(const MedicalStack& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

MedicalStack::MedicalStack(MedicalStack&& other) noexcept
    : top_(other.top_), count_(other.count_) {
    other.top_ = nullptr;
    other.count_ = 0;
}

MedicalStack& MedicalStack::operator=(MedicalStack&& other) noexcept {
    if (this != &other) {
        clear();
        top_ = other.top_;
        count_ = other.count_;
        other.top_ = nullptr;
        other.count_ = 0;
    }
    return *this;
}

// O(1): the new node becomes the top and points to the old top.
void MedicalStack::push(const VisitRecord& record) {
    top_ = new Node{record, top_};
    count_++;
}

// O(1): take the top record, move top down one node, free the old node.
std::optional<VisitRecord> MedicalStack::pop() {
    if (isEmpty()) {
        return std::nullopt;
    }
    Node* oldTop = top_;
    VisitRecord record = oldTop->record;
    top_ = oldTop->next;
    delete oldTop;
    count_--;
    return record;
}

// O(1): look at the top record without removing it.
std::optional<VisitRecord> MedicalStack::peek() const {
    if (isEmpty()) {
        return std::nullopt;
    }
    return top_->record;
}

bool MedicalStack::isEmpty() const {
    return top_ == nullptr;
}

int MedicalStack::size() const {
    return count_;
}

// O(n): free every node.
void MedicalStack::clear() {
    while (top_ != nullptr) {
        Node* next = top_->next;
        delete top_;
        top_ = next;
    }
    count_ = 0;
}

void MedicalStack::print(std::ostream& out) const {
    if (isEmpty()) {
        out << "No visits recorded.\n";
        return;
    }
    int number = 1;
    for (Node* current = top_; current != nullptr; current = current->next) {
        const VisitRecord& v = current->record;
        out << number++ << ". " << v.date
            << " | Doctor " << v.doctorID
            << " | Diagnosis: " << v.diagnosis
            << " | Treatment: " << v.treatment << '\n';
    }
}

// Deep copy that keeps the same order (top stays top).
// We walk the other list from top to bottom and append at the tail of ours.
void MedicalStack::copyFrom(const MedicalStack& other) {
    Node* tail = nullptr;
    for (Node* current = other.top_; current != nullptr; current = current->next) {
        Node* node = new Node{current->record, nullptr};
        if (tail == nullptr) {
            top_ = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }
    count_ = other.count_;
}
