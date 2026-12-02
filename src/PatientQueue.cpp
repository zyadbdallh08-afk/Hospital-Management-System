#include "PatientQueue.h"

// Owner: Fatma Metwally
// Normal patients wait in a circular, bounded array (FIFO).

void PatientQueue::initialize(std::size_t capacity) {
    data_.assign(capacity, Patient{});
    head_ = 0;
    size_ = 0;
}

bool PatientQueue::enqueue(const Patient& patient) {
    if (isFull()) return false;
    std::size_t rear = (head_ + size_) % data_.size();
    data_[rear] = patient;
    size_++;
    return true;
}

std::optional<Patient> PatientQueue::dequeue() {
    if (isEmpty()) return std::nullopt;
    Patient removed = data_[head_];
    head_ = (head_ + 1) % data_.size();
    size_--;
    return removed;
}

std::optional<Patient> PatientQueue::front() const {
    if (isEmpty()) return std::nullopt;
    return data_[head_];
}

std::optional<Patient> PatientQueue::back() const {
    if (isEmpty()) return std::nullopt;
    return data_[(head_ + size_ - 1) % data_.size()];
}

bool PatientQueue::isEmpty() const { return size_ == 0; }

// A destroyed (capacity 0) queue counts as full, so enqueue is rejected.
bool PatientQueue::isFull() const { return size_ == data_.size(); }

void PatientQueue::destroy() {
    data_.clear();
    data_.shrink_to_fit();
    head_ = 0;
    size_ = 0;
}

std::size_t PatientQueue::count() const { return size_; }

int PatientQueue::estimateWaitingTime(int minutesPerPatient) const {
    if (minutesPerPatient < 0) return 0;
    return static_cast<int>(size_) * minutesPerPatient;
}
