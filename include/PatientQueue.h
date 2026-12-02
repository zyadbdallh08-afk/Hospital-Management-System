#pragma once
#include "Models.h"
#include <vector>
#include <optional>
#include <cstddef>

// Owner: Fatma Metwally
class PatientQueue {
public:
    void initialize(std::size_t capacity);
    bool enqueue(const Patient& patient);
    std::optional<Patient> dequeue();
    std::optional<Patient> front() const;
    std::optional<Patient> back() const;
    bool isEmpty() const;
    bool isFull() const;
    void destroy();
    std::size_t count() const;
    int estimateWaitingTime(int minutesPerPatient) const;
private:
    std::vector<Patient> data_;
    std::size_t head_ = 0, size_ = 0;
};
