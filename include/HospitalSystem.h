#ifndef HOSPITAL_SYSTEM_H
#define HOSPITAL_SYSTEM_H

// Owner: Ibrahim Ahmed Mohamed - integration
// hospitalSystem HAS-A queue, a priority queue, a doctor list, a BST, a hash table
// and a map (composition, Lec 3). A patient is found by ID in the BST, and the BST
// gives the National ID that opens the full record (and history) in the hash table.

#include "Models.h"
#include "PatientQueue.h"
#include "EmergencyQueue.h"
#include "DoctorList.h"
#include "MedicalStack.h"
#include "PatientBST.h"
#include "PatientHashTable.h"
#include "HospitalMap.h"

class hospitalSystem {
public:
    hospitalSystem();

    bool registerPatient(const patientType& patient);      // BST + hash table
    bool deletePatient(int patientID);
    patientType* findPatient(int patientID) const;          // BST
    patientRecord* findRecord(int patientID);               // BST -> hash table

    bool joinWaitingLine(int patientID);
    bool joinEmergency(int patientID, severityType severity);
    bool updateSeverity(int patientID, severityType severity);
    bool callNextPatient(patientType& patient);             // emergency first, then the line

    bool addDoctor(const doctorType& doctor) { return doctors.insert(doctor); }
    bool removeDoctor(int doctorID) { return doctors.deleteNode(doctorType(doctorID)); }
    bool recordVisit(const visitRecord& visit);

    void loadSampleData();
    void run();                                             // interactive menu

private:
    queueType<patientType> waitingLine;
    priorityQueueType<patientType> emergency;
    doublyLinkedList<doctorType> doctors;
    bSearchTreeType<patientType> patientsByID;
    hashTable records;
    hospitalMap map;
};

#endif
