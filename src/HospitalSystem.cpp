// Owner: Ibrahim Ahmed Mohamed (system integration / main menu)
#include "HospitalSystem.h"
#include "SystemTests.h"
#include "Validation.h"

#include <algorithm>
#include <charconv>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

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
