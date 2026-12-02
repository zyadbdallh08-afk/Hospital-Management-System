#include "EmergencyQueue.h"

// Owner: Abdulrahman mohamed ali
// Changes a patient's severity inside the SAME heap, then repairs the heap order.

// O(n): sequential search over the heap vector.
int EmergencyQueue::findPatient(int patientID) const {
    for (std::size_t i = 0; i < heap_.size(); i++) {
        if (heap_[i].patient.id == patientID) return static_cast<int>(i);
    }
    return -1;
}

bool EmergencyQueue::updateSeverity(int patientID, Severity severity) {
    int index = findPatient(patientID);
    if (index == -1) return false;
    if (heap_[index].severity == severity) return true;
    heap_[index].severity = severity;
    reHeapify(static_cast<std::size_t>(index));
    return true;
}

// O(log n): move the changed entry up or down until the heap rule holds again.
void EmergencyQueue::reHeapify(std::size_t index) {
    if (index > 0 && higherPriority(heap_[index], heap_[(index - 1) / 2]))
        heapifyUp(index);
    else
        heapifyDown(index);
}
