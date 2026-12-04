// Hospital Management System - Data Structures Project (C++17)
// ALL team parts merged into ONE file. Build:  g++ -std=c++17 Hospital_Management_System.cpp -o hospital

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstddef>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

// ======================================================================
// include/Models.h
// ======================================================================
struct Patient {
    int id{};
    std::string nationalID;
    std::string name;
    int age{};
    std::string gender;
};

struct Doctor {
    int id{};
    std::string name;
    std::string specialization;
};

struct VisitRecord {
    int patientID{};
    int doctorID{};
    std::string date;
    std::string diagnosis;
    std::string treatment;
};

enum class Severity { Normal = 1, Critical = 2 };

// ======================================================================
// include/PatientQueue.h
// ======================================================================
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

// ======================================================================
// include/EmergencyQueue.h
// ======================================================================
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

// ======================================================================
// include/DoctorList.h
// ======================================================================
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

// ======================================================================
// include/MedicalStack.h
// ======================================================================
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

// ======================================================================
// include/PatientBST.h
// ======================================================================
// Owners: Fatma tamer sobhy (insert / search) + Ahmed Abo Amer El-sagher (delete / inorder)
class PatientBST {
public:
    PatientBST() = default;
    ~PatientBST();

    PatientBST(const PatientBST&) = delete;
    PatientBST& operator=(const PatientBST&) = delete;

    bool insert(const Patient& patient);
    std::optional<Patient> search(int patientID) const;
    bool deletePatient(int patientID);
    std::vector<Patient> inorder() const;

private:
    struct Node {
        Patient patient;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    Node* root_ = nullptr;

    Node* createNode(const Patient& patient);
    Node* findMin(Node* node) const;
    Node* erase(Node* node, int patientID, bool& removed);
    void inorderNodes(const Node* node, std::vector<Patient>& result) const;
};

// ======================================================================
// include/PatientHashTable.h
// ======================================================================
// Owner: Ahmed Hazem Mohamed
// Patient records indexed by National ID. Separate chaining with manual linked nodes.
class PatientHashTable {
public:
    explicit PatientHashTable(int bucketCount = 101);
    ~PatientHashTable();
    PatientHashTable(const PatientHashTable&) = delete;
    PatientHashTable& operator=(const PatientHashTable&) = delete;

    bool insertRecord(const Patient& patient);
    std::optional<Patient> searchRecord(const std::string& nationalID) const;
    bool deleteRecord(const std::string& nationalID);

    int count() const;
    bool isEmpty() const;
    void clear();
    void display(std::ostream& out) const;

private:
    struct HashNode {
        Patient data;
        HashNode* next;
    };

    HashNode** table_;
    int size_;
    int total_;

    int hashFunction(const std::string& nationalID) const;
    HashNode* findNode(const std::string& nationalID) const;
};

// ======================================================================
// include/Validation.h
// ======================================================================
bool isValidPatient(const Patient& patient);

// ======================================================================
// include/SystemTests.h
// ======================================================================
// One test function per data structure (each owner keeps their own file in tests/).
void testQueue();        // Fatma Metwally
void testEmergency();    // Abdulaziz Abdulrahman Hassan + Abdulrahman mohamed ali
void testDoctorList();   // Abdelrahman Roshdy Abdelsattar
void testStack();        // Zeyad abdallah gamal
void testBST();          // Fatma tamer sobhy + Ahmed Abo Amer El-sagher
void testHashTable();    // Ahmed Hazem Mohamed
void testIntegration();  // Abdelrahman Ahmed Sayed (shared models / QA)

// Every test function reports its totals here so the final summary is correct.
void recordResult(const std::string& section, int passed, int failed);

// Runs every test and prints a summary. Returns the total number of failed checks.
int runSystemTests();

// ======================================================================
// include/HospitalSystem.h
// ======================================================================
// Owner: Ibrahim Ahmed Mohamed (system integration / main menu)



class HospitalSystem {
public:
    void run();
    bool registerPatient(const Patient& patient);
    bool deletePatient(int patientID);

private:
    enum class QueueType { Normal, Emergency };
    enum class CareStatus { Available, Waiting, InConsultation };

    struct PatientCare {
        MedicalStack history;
        CareStatus status = CareStatus::Available;
    };

    PatientQueue normalQueue_;
    EmergencyQueue emergencyQueue_;
    DoctorList doctors_;
    PatientBST patients_;
    PatientHashTable records_;
    std::map<int, PatientCare> careByID_; // One visit stack and service status per registered ID.
    bool normalQueueReady_ = false;
    bool doctorsReady_ = false;

    PatientQueue& normalQueue();
    DoctorList& doctorList();
    void normalMenu();
    void emergencyMenu();
    void doctorsMenu();
    void historyMenu();
    void joinQueue(QueueType queue);
    void callNextPatient(QueueType queue);
    void completeVisit(int patientID, PatientCare& care);
    void searchByPatientID() const;
};

// ======================================================================
// src/BSTOperations.cpp
// ======================================================================
// Owner: Ahmed Abo Amer El-sagher  (deletion and inorder traversal)
// Works on the same tree as PatientBST.cpp (Fatma tamer sobhy).

PatientBST::Node* PatientBST::findMin(Node* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

PatientBST::Node* PatientBST::erase(Node* node, int patientID, bool& removed) {
    if (node == nullptr) {
        return nullptr;
    }

    if (patientID < node->patient.id) {
        node->left = erase(node->left, patientID, removed);
    } else if (patientID > node->patient.id) {
        node->right = erase(node->right, patientID, removed);
    } else {
        removed = true;

        if (node->left == nullptr) {
            Node* child = node->right;
            delete node;
            return child;
        }
        if (node->right == nullptr) {
            Node* child = node->left;
            delete node;
            return child;
        }

        Node* successor = findMin(node->right);
        node->patient = successor->patient;
        bool removedSuccessor = false;
        node->right = erase(node->right, successor->patient.id, removedSuccessor);
    }
    return node;
}

bool PatientBST::deletePatient(int patientID) {
    bool removed = false;
    root_ = erase(root_, patientID, removed);
    return removed;
}

void PatientBST::inorderNodes(const Node* node, std::vector<Patient>& result) const {
    if (node == nullptr) {
        return;
    }
    inorderNodes(node->left, result);
    result.push_back(node->patient);
    inorderNodes(node->right, result);
}

std::vector<Patient> PatientBST::inorder() const {
    std::vector<Patient> result;
    inorderNodes(root_, result);
    return result;
}

// ======================================================================
// src/DoctorList.cpp
// ======================================================================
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

// ======================================================================
// src/EmergencyQueue.cpp
// ======================================================================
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

// ======================================================================
// src/EmergencySeverity.cpp
// ======================================================================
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

// ======================================================================
// src/HospitalSystem.cpp
// ======================================================================
// Owner: Ibrahim Ahmed Mohamed (system integration / main menu)












namespace {
constexpr int normalQueueCapacity = 50;

struct EndOfInput {};
class IndexSyncError : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

std::string readText(std::string_view prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) throw EndOfInput{};

        const auto first = line.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            const auto last = line.find_last_not_of(" \t\r\n");
            return line.substr(first, last - first + 1);
        }
        std::cout << "Please enter a value.\n";
    }
}

int readInt(std::string_view prompt, int minimum = 1,
            int maximum = std::numeric_limits<int>::max()) {
    for (;;) {
        const auto text = readText(prompt);
        int value{};
        const char* end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, value);
        if (result.ec == std::errc{} && result.ptr == end &&
            value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

int menu(std::string_view title, std::initializer_list<std::string_view> options,
         std::string_view zero = "Back") {
    std::cout << "\n=== " << title << " ===\n";
    int number = 0;
    for (auto option : options) std::cout << ++number << ". " << option << '\n';
    std::cout << "0. " << zero << '\n';
    return readInt("Choice: ", 0, number);
}

Patient readPatient() {
    Patient p;
    p.id = readInt("Patient ID: ");
    p.nationalID = readText("National ID (14 digits): "); // Preserve leading zeroes.
    p.name = readText("Full name: ");
    p.age = readInt("Age: ", 0);
    p.gender = readText("Gender: ");
    return p;
}

Severity readSeverity() {
    return readInt("Severity (1 Normal, 2 Critical): ", 1, 2) == 2
        ? Severity::Critical : Severity::Normal;
}

void printPatient(const Patient& p) {
    std::cout << "Patient " << p.id << " | " << p.name << " | National ID: "
              << p.nationalID << " | Age: " << p.age << " | Gender: " << p.gender << '\n';
}

void showPatient(const std::optional<Patient>& patient, std::string_view emptyMessage) {
    if (patient) printPatient(*patient);
    else std::cout << emptyMessage << '\n';
}

void showVisit(const std::optional<VisitRecord>& visit) {
    if (!visit) {
        std::cout << "No visits on record.\n";
        return;
    }
    std::cout << "Patient " << visit->patientID << " | Doctor " << visit->doctorID
              << " | Date: " << visit->date << "\nDiagnosis: " << visit->diagnosis
              << "\nTreatment: " << visit->treatment << '\n';
}

// The hash change is already applied. Undo it if the BST rejects the same change.
template <typename ChangeTree, typename UndoHash>
bool finishIndexChange(ChangeTree changeTree, UndoHash undoHash) {
    std::exception_ptr originalFailure;
    try {
        if (changeTree()) return true;
    } catch (...) {
        originalFailure = std::current_exception();
    }

    bool restored = false;
    try {
        restored = undoHash();
    } catch (...) {
        throw IndexSyncError("The record index threw an error during rollback.");
    }
    if (!restored) throw IndexSyncError("The record index rejected the rollback.");
    if (originalFailure) std::rethrow_exception(originalFailure);
    return false;
}
} // namespace

bool HospitalSystem::registerPatient(const Patient& patient) {
    if (!isValidPatient(patient) || patients_.search(patient.id) ||
        records_.searchRecord(patient.nationalID)) {
        return false;
    }

    // Reserve the history before changing either index. Registration alone never queues a patient.
    const auto [position, inserted] = careByID_.try_emplace(patient.id);
    if (!inserted) return false;
    try {
        if (records_.insertRecord(patient) && finishIndexChange(
                [&] { return patients_.insert(patient); },
                [&] { return records_.deleteRecord(patient.nationalID); })) {
            return true;
        }
    } catch (...) {
        careByID_.erase(position);
        throw;
    }
    careByID_.erase(position);
    return false;
}

bool HospitalSystem::deletePatient(int patientID) {
    const auto care = careByID_.find(patientID);
    if (care == careByID_.end() || care->second.status != CareStatus::Available) return false;

    const auto patient = patients_.search(patientID);
    if (!patient) return false;
    const auto record = records_.searchRecord(patient->nationalID);
    if (!record || record->id != patientID) return false;

    if (!records_.deleteRecord(patient->nationalID)) return false;
    if (!finishIndexChange([&] { return patients_.deletePatient(patientID); },
                           [&] { return records_.insertRecord(*record); })) {
        return false;
    }
    careByID_.erase(care); // An explicitly deleted patient takes their visit history with them.
    return true;
}

PatientQueue& HospitalSystem::normalQueue() {
    if (!normalQueueReady_) {
        normalQueue_.initialize(normalQueueCapacity);
        normalQueueReady_ = true;
    }
    return normalQueue_;
}

DoctorList& HospitalSystem::doctorList() {
    if (!doctorsReady_) {
        doctors_.initialize();
        doctorsReady_ = true;
    }
    return doctors_;
}

void HospitalSystem::joinQueue(QueueType queue) {
    const int id = readInt("Registered patient ID: ");
    const auto patient = patients_.search(id);
    if (!patient) {
        std::cout << "Register this patient first.\n";
        return;
    }
    auto& care = careByID_.at(id);
    if (care.status != CareStatus::Available) {
        std::cout << "Patient is already waiting or in consultation.\n";
        return;
    }
    const bool admitted = queue == QueueType::Normal
        ? normalQueue().enqueue(*patient)
        : emergencyQueue_.insert(*patient, readSeverity());
    if (admitted) {
        care.status = CareStatus::Waiting;
        std::cout << "Patient added to the waiting queue.\n";
    } else {
        std::cout << "Queue rejected admission.\n";
    }
}

void HospitalSystem::callNextPatient(QueueType queue) {
    const auto patient = queue == QueueType::Normal
        ? normalQueue().dequeue() : emergencyQueue_.removeHighestPriority();
    if (!patient) {
        std::cout << "Queue is empty.\n";
        return;
    }
    careByID_.at(patient->id).status = CareStatus::InConsultation;
    printPatient(*patient);
    std::cout << "Consultation started. Record the visit in Medical history.\n";
}

void HospitalSystem::normalMenu() {
    for (;;) {
        switch (menu("Normal patients", {"Join queue", "Call next patient", "View first patient",
                                         "View last patient", "Queue size and estimated wait"})) {
        case 0: return;
        case 1: joinQueue(QueueType::Normal); break;
        case 2: callNextPatient(QueueType::Normal); break;
        case 3: showPatient(normalQueue().front(), "Queue is empty."); break;
        case 4: showPatient(normalQueue().back(), "Queue is empty."); break;
        case 5: {
            auto& queue = normalQueue();
            const auto count = queue.count();
            std::cout << "Patients waiting: " << count << " / " << normalQueueCapacity << '\n';
            if (count == 0) {
                std::cout << "Estimated wait: 0 minutes.\n";
                break;
            }
            // The queue returns an int for count * minutes.
            const int maxMinutes = std::numeric_limits<int>::max() / static_cast<int>(count);
            const int minutes = readInt("Minutes per patient: ", 1, maxMinutes);
            std::cout << "Estimated wait: " << queue.estimateWaitingTime(minutes) << " minutes.\n";
            break;
        }
        }
    }
}

void HospitalSystem::emergencyMenu() {
    for (;;) {
        switch (menu("Emergency patients", {"Join emergency queue", "Call highest priority",
                                            "View highest priority", "Update severity"})) {
        case 0: return;
        case 1: joinQueue(QueueType::Emergency); break;
        case 2: callNextPatient(QueueType::Emergency); break;
        case 3: showPatient(emergencyQueue_.peek(), "Queue is empty."); break;
        case 4: {
            const int id = readInt("Emergency patient ID: ");
            const bool updated = emergencyQueue_.updateSeverity(id, readSeverity());
            std::cout << (updated ? "Severity updated.\n" : "Patient not in the emergency queue.\n");
            break;
        }
        }
    }
}

void HospitalSystem::doctorsMenu() {
    for (;;) {
        const int choice = menu("Doctors", {"Add doctor", "Remove doctor", "List forward",
                                            "List backward"});
        if (choice == 0) return;
        auto& doctors = doctorList();
        switch (choice) {
        case 1: {
            Doctor doctor;
            doctor.id = readInt("Doctor ID: ");
            doctor.name = readText("Doctor name: ");
            doctor.specialization = readText("Specialization: ");
            std::cout << (doctors.insertDoctor(doctor) ? "Doctor added.\n" : "Doctor not added.\n");
            break;
        }
        case 2: {
            const int id = readInt("Doctor ID: ");
            std::cout << (doctors.deleteDoctor(id) ? "Doctor removed.\n" : "Doctor not found.\n");
            break;
        }
        case 3:
        case 4: {
            const auto list = choice == 3 ? doctors.traverseForward() : doctors.traverseBackward();
            if (list.empty()) std::cout << "No doctors registered.\n";
            for (const Doctor& doctor : list) {
                std::cout << doctor.id << " | " << doctor.name << " | " << doctor.specialization << '\n';
            }
            break;
        }
        }
    }
}

void HospitalSystem::completeVisit(int patientID, PatientCare& care) {
    if (care.status != CareStatus::InConsultation) {
        std::cout << "Call this patient from a queue before recording a visit.\n";
        return;
    }

    VisitRecord visit;
    visit.patientID = patientID;
    visit.doctorID = readInt("Attending doctor ID: ");
    const auto doctors = doctorList().traverseForward();
    const auto matchesDoctor = [&](const Doctor& doctor) { return doctor.id == visit.doctorID; };
    if (std::none_of(doctors.begin(), doctors.end(), matchesDoctor)) {
        std::cout << "Doctor not registered. Consultation is still open.\n";
        return;
    }
    visit.date = readText("Visit date: ");
    visit.diagnosis = readText("Diagnosis: ");
    visit.treatment = readText("Treatment: ");
    care.history.push(visit);
    care.status = CareStatus::Available; // A failed push leaves the consultation open for retry.
    std::cout << "Visit recorded.\n";
}

void HospitalSystem::historyMenu() {
    for (;;) {
        const int choice = menu("Medical history", {"Complete consultation and record visit",
                                                     "View latest visit", "Remove latest visit",
                                                     "View full history (newest first)"});
        if (choice == 0) return;
        const int id = readInt("Patient ID: ");
        const auto entry = careByID_.find(id);
        if (entry == careByID_.end()) {
            std::cout << "Patient not found.\n";
            continue;
        }
        auto& care = entry->second;
        switch (choice) {
        case 1: completeVisit(id, care); break;
        case 2: showVisit(care.history.peek()); break;
        case 3: {
            const auto removed = care.history.pop();
            if (removed) std::cout << "Removed visit:\n";
            showVisit(removed);
            break;
        }
        case 4:
            std::cout << "Visits on record: " << care.history.size() << '\n';
            care.history.print(std::cout);
            break;
        }
    }
}

void HospitalSystem::searchByPatientID() const {
    for (;;) {
        switch (menu("Patient ID search", {"Find patient", "List patients in ID order"})) {
        case 0: return;
        case 1: showPatient(patients_.search(readInt("Patient ID: ")), "Patient not found."); break;
        case 2: {
            const auto list = patients_.inorder();
            if (list.empty()) std::cout << "No patients registered.\n";
            for (const auto& patient : list) printPatient(patient);
            break;
        }
        }
    }
}

void HospitalSystem::run() {
    for (;;) {
        try {
            switch (menu("HOSPITAL MANAGEMENT SYSTEM", {"Normal patients", "Emergency patients",
                         "Doctors", "Medical history", "Search by patient ID", "Search by national ID",
                         "Register patient", "Delete patient", "Run system tests"}, "Exit")) {
            case 0: return;
            case 1: normalMenu(); break;
            case 2: emergencyMenu(); break;
            case 3: doctorsMenu(); break;
            case 4: historyMenu(); break;
            case 5: searchByPatientID(); break;
            case 6:
                showPatient(records_.searchRecord(readText("National ID: ")), "Patient not found.");
                break;
            case 7:
                std::cout << (registerPatient(readPatient()) ? "Patient registered.\n"
                                      : "Registration rejected. Check details and duplicate IDs.\n");
                break;
            case 8: {
                const int id = readInt("Patient ID: ");
                if (deletePatient(id)) std::cout << "Patient and visit history deleted.\n";
                else std::cout << "Deletion rejected. Check the ID and any waiting or open visit.\n";
                break;
            }
            case 9: runSystemTests(); break;
            }
        } catch (const EndOfInput&) {
            return;
        } catch (const IndexSyncError&) {
            throw; // Stop if a failed index update cannot be reversed.
        } catch (const std::exception& error) {
            // Includes unfinished operations from the team's starter modules.
            std::cout << "Operation failed: " << error.what() << '\n';
        }
    }
}

// ======================================================================
// src/MedicalStack.cpp
// ======================================================================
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

// ======================================================================
// src/PatientBST.cpp
// ======================================================================
// Owner: Fatma tamer sobhy  (node creation, destructor, insert, search)
// Deletion and traversal (findMin, erase, deletePatient, inorder) are in
// BSTOperations.cpp — owner: Ahmed Abo Amer El-sagher.

// Allocate one node, copy the patient into it, and initialize both child pointers.
PatientBST::Node* PatientBST::createNode(const Patient& patient) {
    return new Node{patient, nullptr, nullptr};
}

// Release every node using postorder traversal: left subtree, right subtree, then node.
PatientBST::~PatientBST() {
    auto destroy = [](auto&& self, Node* node) -> void {
        if (node == nullptr) {
            return;
        }
        self(self, node->left);
        self(self, node->right);
        delete node;
    };

    destroy(destroy, root_);
    root_ = nullptr;
}

// Insert by patient ID. IDs must be unique; a duplicate ID is rejected.
bool PatientBST::insert(const Patient& patient) {
    Node* parent = nullptr;
    Node* current = root_;

    while (current != nullptr) {
        parent = current;

        if (patient.id == current->patient.id) {
            return false;
        }
        if (patient.id < current->patient.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    Node* newNode = createNode(patient);

    if (parent == nullptr) {
        root_ = newNode;
    } else if (patient.id < parent->patient.id) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    return true;
}

// Search iteratively. Return a copy of the patient, or std::nullopt if not found.
std::optional<Patient> PatientBST::search(int patientID) const {
    const Node* current = root_;

    while (current != nullptr) {
        if (patientID == current->patient.id) {
            return current->patient;
        }
        if (patientID < current->patient.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return std::nullopt;
}

// ======================================================================
// src/PatientHashTable.cpp
// ======================================================================
// Owner: Ahmed Hazem Mohamed

PatientHashTable::PatientHashTable(int bucketCount) {
    size_ = bucketCount;
    if (size_ <= 0) size_ = 1;
    total_ = 0;
    table_ = new HashNode*[size_];
    for (int i = 0; i < size_; i++)
        table_[i] = nullptr;
}

PatientHashTable::~PatientHashTable() {
    clear();
    delete[] table_;
}

// Polynomial rolling hash over the characters (leading zeros are kept).
int PatientHashTable::hashFunction(const std::string& nationalID) const {
    unsigned long long h = 0;
    for (char c : nationalID) {
        h = h * 31 + static_cast<unsigned char>(c);
    }
    return static_cast<int>(h % static_cast<unsigned long long>(size_));
}

PatientHashTable::HashNode* PatientHashTable::findNode(const std::string& nationalID) const {
    HashNode* cur = table_[hashFunction(nationalID)];
    while (cur != nullptr) {
        if (cur->data.nationalID == nationalID)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

// Rejects an empty or duplicate National ID. New node goes to the front of its chain.
bool PatientHashTable::insertRecord(const Patient& patient) {
    if (patient.nationalID.empty())
        return false;
    if (findNode(patient.nationalID) != nullptr)
        return false;

    int index = hashFunction(patient.nationalID);
    table_[index] = new HashNode{patient, table_[index]};
    total_++;
    return true;
}

// Returns a copy of the record, or std::nullopt if it does not exist.
std::optional<Patient> PatientHashTable::searchRecord(const std::string& nationalID) const {
    const HashNode* node = findNode(nationalID);
    if (node == nullptr) return std::nullopt;
    return node->data;
}

bool PatientHashTable::deleteRecord(const std::string& nationalID) {
    int index = hashFunction(nationalID);
    HashNode* cur = table_[index];
    HashNode* prev = nullptr;

    while (cur != nullptr) {
        if (cur->data.nationalID == nationalID) {
            if (prev == nullptr)
                table_[index] = cur->next;
            else
                prev->next = cur->next;

            delete cur;
            total_--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

int PatientHashTable::count() const { return total_; }

bool PatientHashTable::isEmpty() const { return total_ == 0; }

void PatientHashTable::clear() {
    for (int i = 0; i < size_; i++) {
        HashNode* cur = table_[i];
        while (cur != nullptr) {
            HashNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
        table_[i] = nullptr;
    }
    total_ = 0;
}

void PatientHashTable::display(std::ostream& out) const {
    if (total_ == 0) {
        out << "No records\n";
        return;
    }
    for (int i = 0; i < size_; i++) {
        if (table_[i] == nullptr)
            continue;
        out << "Bucket " << i << ": ";
        for (HashNode* cur = table_[i]; cur != nullptr; cur = cur->next) {
            out << cur->data.nationalID << " (" << cur->data.name << ")";
            if (cur->next != nullptr)
                out << " -> ";
        }
        out << '\n';
    }
}

// ======================================================================
// src/PatientQueue.cpp
// ======================================================================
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

// ======================================================================
// src/Validation.cpp
// ======================================================================
// Owner: Abdelrahman Ahmed Sayed (shared models / QA)
// Rules: positive patient ID, non-empty name and gender, age 0..150,
// National ID = exactly 14 digits (Egyptian format, leading zeros allowed).
bool isValidPatient(const Patient& patient) {
    if (patient.id <= 0) return false;
    if (patient.name.empty() || patient.gender.empty()) return false;
    if (patient.age < 0 || patient.age > 150) return false;

    if (patient.nationalID.size() != 14) return false;
    for (char c : patient.nationalID) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// ======================================================================
// tests/SystemTests.cpp
// ======================================================================
// Owner: Abdelrahman Ahmed Sayed (shared models / QA)
// Validation + integration tests, and the final summary of every section.

namespace {

struct SectionResult {
    std::string section;
    int passed;
    int failed;
};

std::vector<SectionResult> results;

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& nationalID, const std::string& name) {
    Patient p;
    p.id = id;
    p.nationalID = nationalID;
    p.name = name;
    p.age = 30;
    p.gender = "M";
    return p;
}

} // namespace

void recordResult(const std::string& section, int sectionPassed, int sectionFailed) {
    results.push_back({section, sectionPassed, sectionFailed});
}

void testIntegration() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Validation & Integration Tests ---\n";

    // Validation rules
    check(isValidPatient(makePatient(1, "29901010101234", "Ali")), "valid patient is accepted");
    check(!isValidPatient(makePatient(0, "29901010101234", "Ali")), "patient ID 0 is rejected");
    check(!isValidPatient(makePatient(1, "2990101010123", "Ali")), "13-digit National ID is rejected");
    check(!isValidPatient(makePatient(1, "2990101010123A", "Ali")), "non-digit National ID is rejected");
    check(!isValidPatient(makePatient(1, "29901010101234", "")), "empty name is rejected");
    check(isValidPatient(makePatient(1, "00101010101234", "Ali")), "leading zeros are allowed");

    // Registration keeps the BST (by ID) and the hash table (by National ID) in sync.
    HospitalSystem hs;
    check(hs.registerPatient(makePatient(10, "29901010101234", "Ali")), "register patient 10");
    check(hs.registerPatient(makePatient(20, "29901010105678", "Sara")), "register patient 20");
    check(!hs.registerPatient(makePatient(10, "29901010109999", "Copy")), "duplicate patient ID is rejected");
    check(!hs.registerPatient(makePatient(30, "29901010101234", "Copy")), "duplicate National ID is rejected");
    check(!hs.registerPatient(makePatient(40, "123", "Bad")), "invalid patient is rejected");

    check(hs.deletePatient(10), "delete patient 10");
    check(!hs.deletePatient(10), "deleting the same patient twice is rejected");
    check(!hs.deletePatient(999), "deleting a missing patient is rejected");
    check(hs.registerPatient(makePatient(10, "29901010101234", "Ali")),
          "after delete, the same ID and National ID can register again (both indexes cleaned)");
    check(!hs.registerPatient(makePatient(50, "29901010105678", "Copy")),
          "National ID of patient 20 is still indexed");

    std::cout << "Integration result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Integration", passed, failed);
}

int runSystemTests() {
    results.clear();
    testQueue();
    testEmergency();
    testDoctorList();
    testStack();
    testBST();
    testHashTable();
    testIntegration();

    int totalPassed = 0, totalFailed = 0;
    std::cout << "\n========== TEST SUMMARY ==========\n";
    for (const auto& r : results) {
        std::cout << "  " << r.section << ": " << r.passed << " passed, " << r.failed << " failed\n";
        totalPassed += r.passed;
        totalFailed += r.failed;
    }
    std::cout << "  TOTAL: " << totalPassed << " passed, " << totalFailed << " failed\n";
    std::cout << "==================================\n";
    return totalFailed;
}

// ======================================================================
// tests/TestBST.cpp
// ======================================================================
namespace T_TestBST {
// Owner: Ahmed Abo Amer El-sagher (tests for insert/search by Fatma tamer sobhy and delete/inorder)

namespace {


int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id) {
    Patient p;
    p.id = id;
    p.nationalID = "2990101" + std::to_string(1000000 + id);
    p.name = "Patient" + std::to_string(id);
    p.age = 30;
    p.gender = "M";
    return p;
}

std::vector<int> idsOf(const PatientBST& tree) {
    std::vector<int> ids;
    for (const Patient& p : tree.inorder())
        ids.push_back(p.id);
    return ids;
}

void fillTree(PatientBST& tree) {
    int keys[] = { 50, 30, 70, 20, 40, 60, 80, 65 };
    for (int k : keys)
        tree.insert(makePatient(k));
}

} // namespace

void testBST() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- PatientBST Tests ---\n";
    {
        PatientBST t;
        check(t.inorder().empty(), "empty tree: inorder is empty");
        check(!t.search(50).has_value(), "empty tree: search finds nothing");
        check(!t.deletePatient(50), "empty tree: delete returns false");
    }
    {
        PatientBST t;
        fillTree(t);
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 70, 80 }), "insert: inorder is ascending");
        check(!t.insert(makePatient(50)), "duplicate ID (root) is rejected");
        check(!t.insert(makePatient(65)), "duplicate ID (leaf) is rejected");
        check(idsOf(t).size() == 8, "duplicate ID: tree is unchanged");
        check(t.search(40).has_value() && t.search(40)->name == "Patient40", "search: existing ID is found with its data");
        check(!t.search(99).has_value(), "search: missing ID is not found");
    }
    {
        PatientBST t;
        fillTree(t);
        check(!t.deletePatient(99), "delete missing ID returns false");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 70, 80 }), "delete missing ID: tree is unchanged");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(20), "delete leaf: returns true");
        check(idsOf(t) == std::vector<int>({ 30, 40, 50, 60, 65, 70, 80 }), "delete leaf: inorder is correct");
        check(!t.search(20).has_value(), "delete leaf: ID is no longer found");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(60), "delete node with a right child only: returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 65, 70, 80 }), "delete node with a right child only: inorder is correct");
        check(t.search(65).has_value(), "delete node with a right child only: its child is still found");
    }
    {
        PatientBST t;
        t.insert(makePatient(10));
        t.insert(makePatient(5));
        t.insert(makePatient(3));
        check(t.deletePatient(5), "delete node with a left child only: returns true");
        check(idsOf(t) == std::vector<int>({ 3, 10 }), "delete node with a left child only: inorder is correct");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(70), "delete node with two children (70): returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 50, 60, 65, 80 }), "delete node with two children (70): inorder is correct");
        check(t.deletePatient(30), "delete node with two children (30): returns true");
        check(idsOf(t) == std::vector<int>({ 20, 40, 50, 60, 65, 80 }), "delete node with two children (30): inorder is correct");
    }
    {
        PatientBST t;
        fillTree(t);
        check(t.deletePatient(50), "delete root: returns true");
        check(idsOf(t) == std::vector<int>({ 20, 30, 40, 60, 65, 70, 80 }), "delete root: inorder is correct");
        check(!t.search(50).has_value(), "delete root: ID is no longer found");
        check(!t.deletePatient(50), "delete the same ID twice: second call returns false");
    }
    {
        PatientBST t;
        fillTree(t);
        int order[] = { 50, 20, 80, 30, 70, 65, 40, 60 };
        for (int id : order)
            t.deletePatient(id);
        check(t.inorder().empty(), "delete all: tree is empty");
        check(t.insert(makePatient(10)), "reuse after empty: insert works");
        check(idsOf(t) == std::vector<int>({ 10 }), "reuse after empty: tree is correct");
    }
    std::cout << "PatientBST result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("BST", passed, failed);
}
} // namespace T_TestBST
void testBST() { T_TestBST::testBST(); }

// ======================================================================
// tests/TestDoctorList.cpp
// ======================================================================
namespace T_TestDoctorList {
// Owner: Abdelrahman Roshdy Abdelsattar

namespace {

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Doctor makeDoctor(int id, const std::string& name, const std::string& specialization) {
    Doctor d;
    d.id = id;
    d.name = name;
    d.specialization = specialization;
    return d;
}

bool idsAre(const std::vector<Doctor>& v, const std::vector<int>& expected) {
    if (v.size() != expected.size()) return false;
    for (std::size_t i = 0; i < v.size(); i++)
        if (v[i].id != expected[i]) return false;
    return true;
}

void fillList(DoctorList& list) {
    list.insertDoctor(makeDoctor(1, "Dr. Ahmed", "Cardiology"));
    list.insertDoctor(makeDoctor(2, "Dr. Sara", "Neurology"));
    list.insertDoctor(makeDoctor(3, "Dr. Omar", "Pediatrics"));
    list.insertDoctor(makeDoctor(4, "Dr. Laila", "Surgery"));
    list.insertDoctor(makeDoctor(5, "Dr. Hany", "Orthopedics"));
}

} // namespace

void testDoctorList() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- DoctorList Tests ---\n";

    {
        DoctorList l;
        check(l.traverseForward().empty(), "empty list: forward is empty");
        check(l.traverseBackward().empty(), "empty list: backward is empty");
        check(!l.deleteDoctor(1), "empty list: delete returns false");
    }
    {
        DoctorList l;
        fillList(l);
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "insert: forward order is 1..5");
        check(idsAre(l.traverseBackward(), {5, 4, 3, 2, 1}), "insert: backward order is 5..1");
        check(l.traverseForward()[1].name == "Dr. Sara", "insert: doctor data stored correctly");
    }
    {
        DoctorList l;
        fillList(l);
        check(!l.insertDoctor(makeDoctor(3, "Dr. Copy", "X")), "duplicate ID is rejected");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "duplicate ID: list is unchanged");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(1), "delete head: returns true");
        check(idsAre(l.traverseForward(), {2, 3, 4, 5}), "delete head: forward is correct");
        check(idsAre(l.traverseBackward(), {5, 4, 3, 2}), "delete head: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(5), "delete tail: returns true");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4}), "delete tail: forward is correct");
        check(idsAre(l.traverseBackward(), {4, 3, 2, 1}), "delete tail: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(l.deleteDoctor(3), "delete middle: returns true");
        check(idsAre(l.traverseForward(), {1, 2, 4, 5}), "delete middle: forward is correct");
        check(idsAre(l.traverseBackward(), {5, 4, 2, 1}), "delete middle: backward is correct");
    }
    {
        DoctorList l;
        fillList(l);
        check(!l.deleteDoctor(99), "delete missing ID returns false");
        check(idsAre(l.traverseForward(), {1, 2, 3, 4, 5}), "delete missing ID: list is unchanged");
    }
    {
        DoctorList l;
        l.insertDoctor(makeDoctor(7, "Dr. Solo", "ER"));
        check(l.deleteDoctor(7), "single element: delete works");
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "single element: list is empty after delete");
        check(l.insertDoctor(makeDoctor(8, "Dr. New", "ER")), "reuse after empty: insert works");
        check(idsAre(l.traverseForward(), {8}) && idsAre(l.traverseBackward(), {8}), "reuse after empty: head and tail are correct");
    }
    {
        DoctorList l;
        fillList(l);
        l.initialize();
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "initialize: list is cleared");
        check(l.insertDoctor(makeDoctor(1, "Dr. Ahmed", "Cardiology")), "initialize: list works after it");
    }
    {
        DoctorList l;
        fillList(l);
        for (int id = 1; id <= 5; id++)
            l.deleteDoctor(id);
        check(l.traverseForward().empty() && l.traverseBackward().empty(), "delete all: list is empty");
    }

    std::cout << "DoctorList result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("DoctorList", passed, failed);
}
} // namespace T_TestDoctorList
void testDoctorList() { T_TestDoctorList::testDoctorList(); }

// ======================================================================
// tests/TestEmergency.cpp
// ======================================================================
namespace T_TestEmergency {
// Owners: Abdulaziz Abdulrahman Hassan (heap tests)
//         Abdulrahman mohamed ali     (severity-update tests)

namespace {

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& name) {
    Patient p;
    p.id = id;
    p.nationalID = "2990000000" + std::to_string(id);
    p.name = name;
    p.age = 20 + id;
    p.gender = "F";
    return p;
}

} // namespace

void testEmergency() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Emergency Queue Tests ---\n";
    EmergencyQueue e;

    //==================== (Abdulaziz Abdulrahman Hassan) ====================
    check(e.isEmpty(), "new emergency queue is empty");
    check(!e.peek().has_value(), "peek on empty queue returns nothing");
    check(!e.removeHighestPriority().has_value(), "remove on empty queue returns nothing");

    check(e.insert(makePatient(1, "Mona"), Severity::Normal), "insert normal patient 1");
    check(e.insert(makePatient(2, "Sara"), Severity::Critical), "insert critical patient 2");
    check(e.insert(makePatient(3, "Omar"), Severity::Normal), "insert normal patient 3");
    check(e.insert(makePatient(4, "Ali"), Severity::Critical), "insert critical patient 4");
    check(!e.insert(makePatient(1, "Mona"), Severity::Critical), "duplicate ID is rejected");
    check(e.count() == 4, "count is 4");

    check(e.peek()->id == 2, "peek gives first critical patient (2)");
    check(e.count() == 4, "peek does not remove the patient");
    check(e.removeHighestPriority()->id == 2, "critical patient 2 is served first");

    check(e.insert(makePatient(5, "Hana"), Severity::Critical), "late critical patient 5 arrives");
    check(e.removeHighestPriority()->id == 4, "critical patient 4 is served next");
    check(e.removeHighestPriority()->id == 5, "late critical patient 5 passes normal patients");
    check(e.removeHighestPriority()->id == 1, "normal patient 1 is served in arrival order");
    check(e.removeHighestPriority()->id == 3, "normal patient 3 is served last");
    check(e.isEmpty(), "emergency queue is empty after removing everyone");

    //==================== (Abdulrahman mohamed ali) ====================
    e.insert(makePatient(10, "Ali"), Severity::Normal);
    e.insert(makePatient(11, "Sara"), Severity::Normal);
    e.insert(makePatient(12, "Omar"), Severity::Normal);
    e.insert(makePatient(13, "Mona"), Severity::Critical);

    check(e.findPatient(10) != -1, "findPatient finds an existing ID");
    check(e.findPatient(99) == -1, "findPatient returns -1 for a missing ID");
    check(!e.updateSeverity(99, Severity::Critical), "updateSeverity on missing ID is rejected");
    check(e.peek()->id == 13, "critical patient 13 is at the top before updates");
    check(e.updateSeverity(12, Severity::Critical), "raise patient 12 to critical");
    check(e.peek()->id == 12, "raised patient 12 (arrived earlier) is now at the top");
    check(e.updateSeverity(12, Severity::Normal), "lower patient 12 back to normal");
    check(e.peek()->id == 13, "after lowering, critical patient 13 is at the top again");
    check(e.updateSeverity(13, Severity::Normal), "lower patient 13 to normal");
    check(e.peek()->id == 10, "all normal: earliest patient 10 is at the top");
    check(e.updateSeverity(11, Severity::Normal), "same severity update is accepted");
    check(e.count() == 4, "count is unchanged after updates");
    check(e.removeHighestPriority()->id == 10, "patient 10 is served");
    check(e.removeHighestPriority()->id == 11, "patient 11 is served");
    check(e.removeHighestPriority()->id == 12, "patient 12 is served");
    check(e.removeHighestPriority()->id == 13, "patient 13 is served last");
    check(e.isEmpty(), "emergency queue is empty after severity tests");

    std::cout << "Emergency result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Emergency", passed, failed);
}
} // namespace T_TestEmergency
void testEmergency() { T_TestEmergency::testEmergency(); }

// ======================================================================
// tests/TestHashTable.cpp
// ======================================================================
namespace T_TestHashTable {
// Owner: Ahmed Hazem Mohamed

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool ok) {
    if (ok) { std::cout << "  [PASS] " << name << "\n"; passed++; }
    else    { std::cout << "  [FAIL] " << name << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& nid, const std::string& name, int age,
                    const std::string& gender) {
    Patient p;
    p.id = id;
    p.nationalID = nid;
    p.name = name;
    p.age = age;
    p.gender = gender;
    return p;
}

} // namespace

void testHashTable() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Hash Table Tests ---\n";

    PatientHashTable t;

    check("insert first patient", t.insertRecord(makePatient(1, "29901010101234", "Ali Hassan", 25, "Male")));
    check("count is 1", t.count() == 1);

    auto found = t.searchRecord("29901010101234");
    check("search finds Ali", found.has_value() && found->name == "Ali Hassan");
    check("search for id that is not there", !t.searchRecord("99999999999999").has_value());

    check("duplicate national id rejected", !t.insertRecord(makePatient(2, "29901010101234", "Other", 30, "Male")));
    check("count still 1", t.count() == 1);
    check("old record not changed", t.searchRecord("29901010101234")->name == "Ali Hassan");

    check("empty national id rejected", !t.insertRecord(makePatient(3, "", "No ID", 20, "Male")));

    t.insertRecord(makePatient(4, "00123456789012", "Mona", 22, "Female"));
    check("leading zero kept", t.searchRecord("00123456789012").has_value());
    check("without the zeros it is a different id", !t.searchRecord("123456789012").has_value());

    check("delete Ali", t.deleteRecord("29901010101234"));
    check("Ali not found after delete", !t.searchRecord("29901010101234").has_value());
    check("delete same id again fails", !t.deleteRecord("29901010101234"));
    check("delete id that never existed", !t.deleteRecord("55555555555555"));
    check("count is 1 after delete", t.count() == 1);

    check("insert Ali again after delete", t.insertRecord(makePatient(1, "29901010101234", "Ali Hassan", 25, "Male")));

    PatientHashTable empty;
    check("search in empty table", !empty.searchRecord("11111111111111").has_value());
    check("delete in empty table", !empty.deleteRecord("11111111111111"));
    check("empty table isEmpty", empty.isEmpty());

    PatientHashTable small(1);
    small.insertRecord(makePatient(1, "30000000000001", "A", 20, "Male"));
    small.insertRecord(makePatient(2, "30000000000002", "B", 21, "Female"));
    small.insertRecord(makePatient(3, "30000000000003", "C", 22, "Male"));

    check("3 patients in same bucket", small.count() == 3);
    check("collision find A", small.searchRecord("30000000000001")->name == "A");
    check("collision find B", small.searchRecord("30000000000002")->name == "B");
    check("collision find C", small.searchRecord("30000000000003")->name == "C");

    check("delete middle of chain", small.deleteRecord("30000000000002"));
    check("B is gone", !small.searchRecord("30000000000002").has_value());
    check("A and C still there", small.searchRecord("30000000000001").has_value() &&
                                 small.searchRecord("30000000000003").has_value());
    check("delete first of chain", small.deleteRecord("30000000000003"));
    check("delete last one left", small.deleteRecord("30000000000001"));
    check("table empty again", small.isEmpty());

    PatientHashTable many(11);
    bool allInserted = true;
    for (int i = 0; i < 200; i++) {
        std::string nid = std::to_string(10000000000000LL + i);
        if (!many.insertRecord(makePatient(i, nid, "Patient" + std::to_string(i), 20, "Male")))
            allInserted = false;
    }
    check("200 inserts work", allInserted && many.count() == 200);

    bool allFound = true;
    for (int i = 0; i < 200; i++) {
        std::string nid = std::to_string(10000000000000LL + i);
        auto p = many.searchRecord(nid);
        if (!p || p->id != i)
            allFound = false;
    }
    check("all 200 found", allFound);

    many.clear();
    check("clear works", many.isEmpty() && !many.searchRecord("10000000000000").has_value());

    std::cout << "HashTable result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("HashTable", passed, failed);
}
} // namespace T_TestHashTable
void testHashTable() { T_TestHashTable::testHashTable(); }

// ======================================================================
// tests/TestQueue.cpp
// ======================================================================
namespace T_TestQueue {
// Owner: Fatma Metwally
// Tests: FIFO, empty, full, wrap-around, front/back, count, waiting estimate, destroy/reinitialize.

namespace {

int passed = 0, failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) { std::cout << "  [PASS] " << message << "\n"; passed++; }
    else           { std::cout << "  [FAIL] " << message << "\n"; failed++; }
}

Patient makePatient(int id, const std::string& name) {
    Patient p;
    p.id = id;
    p.nationalID = "2990000000" + std::to_string(id);
    p.name = name;
    p.age = 20 + id;
    p.gender = "F";
    return p;
}

} // namespace

void testQueue() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Queue Tests ---\n";
    PatientQueue q;
    q.initialize(3);

    check(q.isEmpty(), "new queue is empty");
    check(!q.isFull(), "new queue is not full");
    check(q.count() == 0, "count is 0 at start");
    check(!q.dequeue().has_value(), "dequeue on empty queue returns nothing");
    check(!q.front().has_value(), "front on empty queue returns nothing");
    check(!q.back().has_value(), "back on empty queue returns nothing");
    check(q.enqueue(makePatient(1, "Ali")), "enqueue patient 1");
    check(q.enqueue(makePatient(2, "Sara")), "enqueue patient 2");
    check(q.enqueue(makePatient(3, "Omar")), "enqueue patient 3");
    check(q.count() == 3, "count is 3 after three enqueues");
    check(q.front()->id == 1, "front is the first patient (1)");
    check(q.back()->id == 3, "back is the last patient (3)");

    check(q.isFull(), "queue is full");
    check(!q.enqueue(makePatient(4, "Mona")), "enqueue on full queue is rejected");
    check(q.count() == 3, "count is still 3 after rejected enqueue");

    check(q.estimateWaitingTime(5) == 15, "waiting time = 15 for 3 patients x 5 min");

    check(q.dequeue()->id == 1, "dequeue gives patient 1 first");
    check(q.dequeue()->id == 2, "dequeue gives patient 2 second");
    check(q.count() == 1, "count is 1 after two dequeues");
    check(q.estimateWaitingTime(5) == 5, "waiting time = 5 for 1 patient");

    check(q.enqueue(makePatient(4, "Mona")), "enqueue patient 4 (wrap-around)");
    check(q.enqueue(makePatient(5, "Hana")), "enqueue patient 5 (wrap-around)");
    check(q.isFull(), "queue is full again after wrap-around");
    check(q.back()->id == 5, "back is patient 5 after wrap-around");
    check(q.dequeue()->id == 3, "FIFO still correct: patient 3");
    check(q.dequeue()->id == 4, "FIFO still correct: patient 4");
    check(q.dequeue()->id == 5, "FIFO still correct: patient 5");
    check(q.isEmpty(), "queue is empty after removing everyone");
    check(q.estimateWaitingTime(5) == 0, "waiting time = 0 for empty queue");

    q.enqueue(makePatient(6, "Nour"));
    q.destroy();
    check(q.isEmpty(), "queue is empty after destroy");
    check(!q.enqueue(makePatient(7, "Test")), "enqueue after destroy is rejected");
    q.initialize(2);
    check(q.enqueue(makePatient(8, "Yara")), "enqueue works after re-initialize");
    check(q.front()->name == "Yara", "front data is correct after re-initialize");

    std::cout << "Queue result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Queue", passed, failed);
}
} // namespace T_TestQueue
void testQueue() { T_TestQueue::testQueue(); }

// ======================================================================
// tests/TestStack.cpp
// ======================================================================
namespace T_TestStack {
// Owner: Zeyad abdallah gamal
// Tests: LIFO order, empty pop/peek, independent history per patient, copies.

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        passed++;
        std::cout << "  PASS: " << name << '\n';
    } else {
        failed++;
        std::cout << "  FAIL: " << name << '\n';
    }
}

VisitRecord makeVisit(int patientID, int doctorID, const std::string& date,
                      const std::string& diagnosis) {
    return VisitRecord{patientID, doctorID, date, diagnosis, "Treatment for " + diagnosis};
}

} // namespace

void testStack() {
    passed = 0;
    failed = 0;
    std::cout << "\n--- Stack (Medical History) Tests ---\n";

    // 1) Empty stack
    MedicalStack empty;
    check(empty.isEmpty(), "new stack is empty");
    check(empty.size() == 0, "new stack has size 0");
    check(!empty.peek().has_value(), "peek on empty stack returns nullopt");
    check(!empty.pop().has_value(), "pop on empty stack returns nullopt");
    check(empty.isEmpty(), "stack is still empty after failed pop");

    // 2) Two visits: the last visit comes out first (LIFO)
    MedicalStack history;
    history.push(makeVisit(1, 10, "2026-11-01", "Flu"));
    history.push(makeVisit(1, 11, "2026-11-20", "Back pain"));
    check(!history.isEmpty(), "stack is not empty after two pushes");
    check(history.size() == 2, "size is 2 after two pushes");

    auto top = history.peek();
    check(top.has_value() && top->diagnosis == "Back pain", "peek shows the latest visit");
    check(history.size() == 2, "peek does not remove anything");

    auto first = history.pop();
    check(first.has_value() && first->date == "2026-11-20", "first pop returns the latest visit");
    auto second = history.pop();
    check(second.has_value() && second->date == "2026-11-01", "second pop returns the older visit");
    check(history.isEmpty(), "stack is empty after popping everything");
    check(!history.pop().has_value(), "extra pop returns nullopt");

    // 3) Every patient has an independent history (same idea as histories_ in HospitalSystem)
    std::map<int, MedicalStack> histories;
    histories[1].push(makeVisit(1, 10, "2026-11-02", "Cold"));
    histories[2].push(makeVisit(2, 12, "2026-11-03", "Fracture"));
    histories[2].push(makeVisit(2, 12, "2026-11-10", "Follow-up"));
    check(histories[1].size() == 1, "patient 1 has 1 visit");
    check(histories[2].size() == 2, "patient 2 has 2 visits");
    histories[2].pop();
    check(histories[1].peek()->diagnosis == "Cold", "popping patient 2 does not touch patient 1");
    check(histories[2].peek()->diagnosis == "Fracture", "patient 2 top is now the older visit");

    // 4) A copy is a separate stack with the same order
    MedicalStack original;
    original.push(makeVisit(3, 10, "2026-10-01", "A"));
    original.push(makeVisit(3, 10, "2026-10-02", "B"));
    MedicalStack copy = original;
    copy.pop();
    check(original.size() == 2, "changing the copy does not change the original");
    check(original.peek()->diagnosis == "B", "original keeps its top after copy");
    check(copy.peek()->diagnosis == "A", "copy keeps the same order");

    // 5) clear() frees everything and the stack is usable again
    original.clear();
    check(original.isEmpty() && original.size() == 0, "clear empties the stack");
    original.push(makeVisit(3, 10, "2026-12-01", "C"));
    check(original.peek()->diagnosis == "C", "stack works again after clear");

    std::cout << "Stack result: " << passed << " passed, " << failed << " failed.\n";
    recordResult("Stack", passed, failed);
}
} // namespace T_TestStack
void testStack() { T_TestStack::testStack(); }

// ======================================================================
// main.cpp
// ======================================================================
// ======================================================================
// main — runs EVERY part of the project at once:
//   1) a full automatic demo of all six data structures + the integration
//   2) all unit and integration tests
//   3) (optional) the interactive hospital menu
// ======================================================================
namespace demo {

void title(const std::string& t) {
    std::cout << "\n==================================================\n"
              << "  " << t << "\n"
              << "==================================================\n";
}

void show(const Patient& p) {
    std::cout << "  #" << p.id << "  " << p.name << "  (NID " << p.nationalID
              << ", age " << p.age << ", " << p.gender << ")\n";
}

void showDoctors(const std::vector<Doctor>& v) {
    for (const Doctor& d : v)
        std::cout << "  Dr #" << d.id << "  " << d.name << "  - " << d.specialization << '\n';
}

void runAll() {
    const std::vector<Patient> patients = {
        {50, "29801011234567", "Ahmed Ali",     30, "Male"},
        {30, "29902021234567", "Mona Hassan",   25, "Female"},
        {70, "30003031234567", "Omar Khaled",   40, "Male"},
        {20, "30104041234567", "Sara Mahmoud",  19, "Female"},
        {40, "29505051234567", "Youssef Adel",  52, "Male"},
        {60, "29206061234567", "Nour Samir",    61, "Female"},
    };

    // ---------- Validation ----------
    title("0. Validation (Models / Validation)");
    for (const Patient& p : patients)
        std::cout << "  Patient #" << p.id << " valid? " << (isValidPatient(p) ? "yes" : "no") << '\n';
    Patient bad{-1, "123", "", 200, ""};
    std::cout << "  Bad patient (id -1, NID '123') valid? " << (isValidPatient(bad) ? "yes" : "no") << '\n';

    // ---------- A. Queue ----------
    title("A. Normal patients - Circular Queue (FIFO)");
    PatientQueue q;
    q.initialize(4);
    for (const Patient& p : patients) {
        bool ok = q.enqueue(p);
        std::cout << "  enqueue #" << p.id << (ok ? "  -> joined" : "  -> QUEUE FULL, rejected") << '\n';
    }
    std::cout << "  count = " << q.count()
              << ", estimated wait (10 min each) = " << q.estimateWaitingTime(10) << " min\n";
    if (auto f = q.front()) std::cout << "  front = #" << f->id << " " << f->name << '\n';
    if (auto b = q.back())  std::cout << "  back  = #" << b->id << " " << b->name << '\n';
    while (auto p = q.dequeue()) std::cout << "  call next -> #" << p->id << " " << p->name << '\n';
    std::cout << "  queue empty now? " << (q.isEmpty() ? "yes" : "no") << '\n';

    // ---------- B. Emergency heap ----------
    title("B. Emergency - Max-Heap Priority Queue");
    EmergencyQueue er;
    er.insert(patients[0], Severity::Normal);
    er.insert(patients[1], Severity::Critical);
    er.insert(patients[2], Severity::Normal);
    er.insert(patients[3], Severity::Critical);
    std::cout << "  inserted #50 Normal, #30 Critical, #70 Normal, #20 Critical\n";
    if (auto top = er.peek()) std::cout << "  peek (highest priority) = #" << top->id << '\n';
    std::cout << "  update #70 -> Critical: " << (er.updateSeverity(70, Severity::Critical) ? "done" : "not found") << '\n';
    std::cout << "  findPatient(999) = " << er.findPatient(999) << "  (-1 = not found)\n";
    std::cout << "  serving order:";
    while (auto p = er.removeHighestPriority()) std::cout << " #" << p->id;
    std::cout << "\n";

    // ---------- C. Doctors ----------
    title("C. Doctors - Doubly Linked List");
    DoctorList docs;
    docs.insertDoctor({3, "Dr. Karim",  "Cardiology"});
    docs.insertDoctor({1, "Dr. Hala",   "Pediatrics"});
    docs.insertDoctor({2, "Dr. Tarek",  "Orthopedics"});
    std::cout << "  duplicate Dr #2 inserted? " << (docs.insertDoctor({2, "Dup", "X"}) ? "yes" : "no") << '\n';
    std::cout << "  forward:\n";  showDoctors(docs.traverseForward());
    std::cout << "  backward:\n"; showDoctors(docs.traverseBackward());
    std::cout << "  delete Dr #1: " << (docs.deleteDoctor(1) ? "done" : "not found") << '\n';
    showDoctors(docs.traverseForward());

    // ---------- D. Medical history stack ----------
    title("D. Medical history - Stack (LIFO)");
    MedicalStack history;
    history.push({50, 3, "2026-10-01", "Flu",          "Rest + fluids"});
    history.push({50, 2, "2026-11-05", "Knee pain",    "Physiotherapy"});
    history.push({50, 3, "2026-12-01", "Check-up",     "None"});
    std::cout << "  patient #50 has " << history.size() << " visits (newest first):\n";
    history.print(std::cout);
    if (auto v = history.peek()) std::cout << "  latest visit: " << v->date << " - " << v->diagnosis << '\n';
    if (auto v = history.pop())  std::cout << "  removed latest: " << v->date << '\n';
    history.print(std::cout);

    // ---------- E. BST ----------
    title("E. Search by patient ID - Binary Search Tree");
    PatientBST bst;
    for (const Patient& p : patients) bst.insert(p);
    std::cout << "  in-order (sorted by ID):\n";
    for (const Patient& p : bst.inorder()) show(p);
    if (auto p = bst.search(40)) { std::cout << "  search 40 -> found:\n"; show(*p); }
    std::cout << "  search 99 -> " << (bst.search(99) ? "found" : "not found") << '\n';
    std::cout << "  delete 50 (root): " << (bst.deletePatient(50) ? "done" : "not found") << "; IDs now:";
    for (const Patient& p : bst.inorder()) std::cout << ' ' << p.id;
    std::cout << '\n';

    // ---------- F. Hash table ----------
    title("F. Search by National ID - Hash Table (chaining)");
    PatientHashTable table(7);
    for (const Patient& p : patients) table.insertRecord(p);
    std::cout << "  " << table.count() << " records:\n";
    table.display(std::cout);
    if (auto p = table.searchRecord("30003031234567")) { std::cout << "  lookup 30003031234567 ->\n"; show(*p); }
    std::cout << "  delete 29902021234567: " << (table.deleteRecord("29902021234567") ? "done" : "not found")
              << ", records left = " << table.count() << '\n';

    // ---------- Integration ----------
    title("G. Integration - HospitalSystem (BST + Hash + History together)");
    HospitalSystem hs;
    for (const Patient& p : patients)
        std::cout << "  register #" << p.id << ": " << (hs.registerPatient(p) ? "ok" : "rejected") << '\n';
    std::cout << "  register duplicate #50: " << (hs.registerPatient(patients[0]) ? "ok" : "rejected") << '\n';
    std::cout << "  delete #20: " << (hs.deletePatient(20) ? "ok" : "not found") << '\n';
    std::cout << "  register #20 again: " << (hs.registerPatient(patients[3]) ? "ok" : "rejected") << '\n';
}

} // namespace demo

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") return runSystemTests() == 0 ? 0 : 1;
    if (argc > 1 && std::string(argv[1]) == "--menu") { HospitalSystem system; system.run(); return 0; }

    std::cout << "##################################################\n"
              << "#   HOSPITAL MANAGEMENT SYSTEM - FULL RUN         #\n"
              << "##################################################\n";

    demo::runAll();

    demo::title("H. All tests (every data structure + integration)");
    int failed = runSystemTests();

    std::cout << "\n##################################################\n"
              << "#   DONE - every part ran successfully            #\n"
              << "#   (interactive menu: run with --menu)           #\n"
              << "##################################################\n";
    return failed == 0 ? 0 : 1;
}
