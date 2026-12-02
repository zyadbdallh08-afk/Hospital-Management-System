#include "EmergencyQueue.h"
#include <utility>

// Owner: Abdulaziz Abdulrahman Hassan
// Insert is O(n) because of the duplicate-ID check; heap repair is O(log n).

bool EmergencyQueue::insert(const Patient& patient, Severity severity) {
    for (const Entry& entry : heap_) {
        if (entry.patient.id == patient.id) return false;
    }
    heap_.push_back({patient, severity, nextOrder_++});
    heapifyUp(heap_.size() - 1);
    return true;
}

std::optional<Patient> EmergencyQueue::removeHighestPriority() {
    if (isEmpty()) return std::nullopt;
    Patient removed = heap_.front().patient;
    heap_.front() = heap_.back();
    heap_.pop_back();
    if (!isEmpty()) heapifyDown(0);
    return removed;
}

std::optional<Patient> EmergencyQueue::peek() const {
    if (isEmpty()) return std::nullopt;
    return heap_.front().patient;
}

bool EmergencyQueue::isEmpty() const { return heap_.empty(); }

std::size_t EmergencyQueue::count() const { return heap_.size(); }

bool EmergencyQueue::higherPriority(const Entry& a, const Entry& b) const {
    if (a.severity != b.severity) return a.severity > b.severity;
    return a.order < b.order;
}

void EmergencyQueue::heapifyUp(std::size_t index) {
    while (index > 0) {
        std::size_t parent = (index - 1) / 2;
        if (!higherPriority(heap_[index], heap_[parent])) break;
        std::swap(heap_[index], heap_[parent]);
        index = parent;
    }
}

void EmergencyQueue::heapifyDown(std::size_t index) {
    while (true) {
        std::size_t left = 2 * index + 1;
        std::size_t right = 2 * index + 2;
        std::size_t best = index;
        if (left < heap_.size() && higherPriority(heap_[left], heap_[best])) best = left;
        if (right < heap_.size() && higherPriority(heap_[right], heap_[best])) best = right;
        if (best == index) break;
        std::swap(heap_[index], heap_[best]);
        index = best;
    }
}
