#pragma once

// Owner: Ibrahim Ahmed Mohamed (system integration / main menu)

#include "DoctorList.h"
#include "EmergencyQueue.h"
#include "MedicalStack.h"
#include "PatientBST.h"
#include "PatientHashTable.h"
#include "PatientQueue.h"
#include <map>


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
