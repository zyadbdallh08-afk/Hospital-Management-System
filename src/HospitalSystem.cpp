#include "HospitalSystem.h"
#include <iostream>
#include <limits>

// Owner: Ibrahim Ahmed Mohamed

hospitalSystem::hospitalSystem() : waitingLine(50), emergency(10), records(101), map(10) {
    const char* departments[] = {"Reception", "Emergency", "Radiology", "Lab", "Surgery", "ICU", "Pharmacy"};
    for (const char* name : departments)
        map.addDepartment(name);
    int corridors[][2] = {{0, 1}, {0, 3}, {0, 6}, {1, 2}, {1, 4}, {2, 3}, {4, 5}, {3, 6}};
    for (auto& c : corridors)
        map.addCorridor(c[0], c[1]);
}

bool hospitalSystem::registerPatient(const patientType& patient) {
    if (!isValidPatient(patient)) return false;
    if (findPatient(patient.getID()) != nullptr) return false;
    if (!records.insertRecord(patient)) return false;           // National ID already used
    patientsByID.insert(patient);
    return true;
}

bool hospitalSystem::deletePatient(int patientID) {
    patientType* patient = findPatient(patientID);
    if (patient == nullptr) return false;
    if (emergency.findItem(*patient) != -1) return false;        // still waiting in the ER
    records.deleteRecord(patient->getNationalID());               // removes the history too
    return patientsByID.deleteNode(patientType(patientID));
}

patientType* hospitalSystem::findPatient(int patientID) const {
    return patientsByID.search(patientType(patientID));
}

patientRecord* hospitalSystem::findRecord(int patientID) {
    patientType* patient = findPatient(patientID);
    return patient == nullptr ? nullptr : records.searchRecord(patient->getNationalID());
}

bool hospitalSystem::joinWaitingLine(int patientID) {
    patientType* patient = findPatient(patientID);
    return patient != nullptr && waitingLine.enqueue(*patient);
}

bool hospitalSystem::joinEmergency(int patientID, severityType severity) {
    patientType* patient = findPatient(patientID);
    return patient != nullptr && emergency.insert(*patient, severity);
}

bool hospitalSystem::updateSeverity(int patientID, severityType severity) {
    return emergency.updatePriority(patientType(patientID), severity);
}

bool hospitalSystem::callNextPatient(patientType& patient) {
    if (emergency.removeHighest(patient)) return true;
    return waitingLine.dequeue(patient);
}

bool hospitalSystem::recordVisit(const visitRecord& visit) {
    if (!doctors.search(doctorType(visit.doctorID))) return false;
    patientRecord* record = findRecord(visit.patientID);
    if (record == nullptr) return false;
    record->history.push(visit);
    return true;
}

void hospitalSystem::loadSampleData() {
    addDoctor(doctorType(3, "Karim", "Fathy", "Cardiology"));
    addDoctor(doctorType(1, "Hala", "Nabil", "Pediatrics"));
    addDoctor(doctorType(2, "Tarek", "Saad", "Orthopedics"));
    registerPatient(patientType(50, "29801011234567", "Ahmed", "Ali", 30, 'M'));
    registerPatient(patientType(30, "29902021234567", "Mona", "Hassan", 25, 'F'));
    registerPatient(patientType(70, "30003031234567", "Omar", "Khaled", 40, 'M'));
    registerPatient(patientType(20, "30104041234567", "Sara", "Mahmoud", 19, 'F'));
}

// ---------------- interactive menu ----------------

static int readInt(const char* prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}

static std::string readWord(const char* prompt) {
    std::string word;
    std::cout << prompt;
    std::cin >> word;
    return word;
}

static std::string readLine(const char* prompt) {
    std::string line;
    std::cout << prompt;
    std::cin >> std::ws;
    std::getline(std::cin, line);
    return line;
}

void hospitalSystem::run() {
    while (true) {
        std::cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n"
                  << " 1. Register patient          9. Waiting line status\n"
                  << " 2. Find patient by ID       10. Add doctor\n"
                  << " 3. Find by National ID      11. Remove doctor\n"
                  << " 4. Delete patient           12. List doctors\n"
                  << " 5. Join waiting line        13. Record visit\n"
                  << " 6. Emergency arrival        14. Medical history\n"
                  << " 7. Update severity          15. All patients (by ID)\n"
                  << " 8. Call next patient        16. Route between departments\n"
                  << " 0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0 || std::cin.eof()) return;

        patientType patient;
        switch (choice) {
        case 1: {
            int id = readInt("Patient ID: ");
            std::string nid = readWord("National ID (14 digits): ");
            std::string first = readWord("First name: ");
            std::string last = readWord("Last name: ");
            int age = readInt("Age: ");
            char gender = readWord("Gender (M/F): ")[0];
            bool ok = registerPatient(patientType(id, nid, first, last, age, gender));
            std::cout << (ok ? "Registered.\n" : "Rejected: check the data or duplicate IDs.\n");
            break;
        }
        case 2: {
            patientType* p = findPatient(readInt("Patient ID: "));
            if (p) std::cout << *p << '\n'; else std::cout << "Not found.\n";
            break;
        }
        case 3: {
            patientRecord* r = records.searchRecord(readWord("National ID: "));
            if (r) std::cout << r->info << '\n'; else std::cout << "Not found.\n";
            break;
        }
        case 4:
            std::cout << (deletePatient(readInt("Patient ID: ")) ? "Deleted.\n"
                                                                 : "Not deleted (missing or in the ER).\n");
            break;
        case 5:
            std::cout << (joinWaitingLine(readInt("Patient ID: ")) ? "Added to the line.\n" : "Not added.\n");
            break;
        case 6: {
            int id = readInt("Patient ID: ");
            severityType s = readInt("Severity (1 Normal, 2 Critical): ") == 2 ? CRITICAL : NORMAL;
            std::cout << (joinEmergency(id, s) ? "Added to the emergency queue.\n" : "Not added.\n");
            break;
        }
        case 7: {
            int id = readInt("Patient ID: ");
            severityType s = readInt("New severity (1 Normal, 2 Critical): ") == 2 ? CRITICAL : NORMAL;
            std::cout << (updateSeverity(id, s) ? "Updated.\n" : "Not in the emergency queue.\n");
            break;
        }
        case 8:
            if (callNextPatient(patient)) std::cout << "Now serving: " << patient << '\n';
            else std::cout << "Nobody is waiting.\n";
            break;
        case 9:
            std::cout << "Waiting: " << waitingLine.size() << " | Emergency: " << emergency.size() << '\n';
            if (!waitingLine.isEmptyQueue())
                std::cout << "Front: " << waitingLine.front() << "\nBack:  " << waitingLine.back()
                          << "\nEstimated wait (15 min, 2 doctors): "
                          << waitingLine.estimateWaitingTime(15, 2) << " min\n";
            break;
        case 10: {
            int id = readInt("Doctor ID: ");
            std::string first = readWord("First name: ");
            std::string last = readWord("Last name: ");
            std::string spec = readWord("Specialization: ");
            std::cout << (addDoctor(doctorType(id, first, last, spec)) ? "Added.\n" : "Duplicate ID.\n");
            break;
        }
        case 11:
            std::cout << (removeDoctor(readInt("Doctor ID: ")) ? "Removed.\n" : "Not found.\n");
            break;
        case 12:
            std::cout << "Forward:\n";
            doctors.print(std::cout, "\n");
            std::cout << "Backward:\n";
            doctors.reversePrint(std::cout, "\n");
            break;
        case 13: {
            visitRecord v;
            v.patientID = readInt("Patient ID: ");
            v.doctorID = readInt("Doctor ID: ");
            v.date = readWord("Date (YYYY-MM-DD): ");
            v.diagnosis = readLine("Diagnosis: ");
            v.treatment = readLine("Treatment: ");
            std::cout << (recordVisit(v) ? "Visit saved.\n" : "Unknown patient or doctor.\n");
            break;
        }
        case 14: {
            patientRecord* r = findRecord(readInt("Patient ID: "));
            if (r == nullptr) { std::cout << "Not found.\n"; break; }
            printStack(r->history, std::cout);
            if (!r->history.isEmptyStack() && readInt("Remove latest visit? (1 yes / 0 no): ") == 1)
                r->history.pop();
            break;
        }
        case 15:
            patientsByID.inorderTraversal(std::cout, "\n");
            break;
        case 16: {
            std::cout << "Departments: Reception Emergency Radiology Lab Surgery ICU Pharmacy\n";
            int from = map.findDepartment(readWord("From: "));
            int to = map.findDepartment(readWord("To: "));
            int steps = map.shortestRoute(from, to, std::cout);
            if (steps < 0) std::cout << "No route (check the names)";
            std::cout << '\n';
            break;
        }
        default:
            std::cout << "Unknown choice.\n";
        }
    }
}
