#pragma once
#include "Models.h"
#include <vector>
#include <optional>
#include <cstddef>

// Owners: Abdulaziz Abdulrahman Hassan (heap: insert / remove / peek)
//         Abdulrahman mohamed ali     (severity update: findPatient / updateSeverity / reHeapify)
// Binary max-heap: Critical before Normal, ties broken by arrival order.
class EmergencyQueue {
public:
    // --- Abdulaziz Abdulrahman Hassan ---
    bool insert(const Patient& patient, Severity severity);
    std::optional<Patient> removeHighestPriority();
    std::optional<Patient> peek() const;
    bool isEmpty() const;
    std::size_t count() const;

    // --- Abdulrahman mohamed ali ---
    int findPatient(int patientID) const;   // index in the heap, or -1 if missing
    bool updateSeverity(int patientID, Severity severity);

private:
    struct Entry { Patient patient; Severity severity; std::size_t order; };
    std::vector<Entry> heap_;
    std::size_t nextOrder_ = 0;

    bool higherPriority(const Entry& a, const Entry& b) const;
    void heapifyUp(std::size_t index);
    void heapifyDown(std::size_t index);
    void reHeapify(std::size_t index);       // Abdulrahman mohamed ali
};
