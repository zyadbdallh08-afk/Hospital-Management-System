#ifndef SYSTEM_TESTS_H
#define SYSTEM_TESTS_H

// Owner: Abdelrahman Ahmed Sayed - testing
// Each member has one test function in tests/. main() runs all of them.

#include <string>

void check(bool condition, const std::string& message);
void section(const std::string& title);

void testModels();       // Abdelrahman Ahmed Sayed
void testQueue();        // Fatma Metwally
void testEmergency();    // Abdulaziz Abdulrahman Hassan + Abdulrahman mohamed ali
void testDoctorList();   // Abdelrahman Roshdy Abdelsattar
void testStack();        // Zeyad abdallah gamal
void testBST();          // Fatma tamer sobhy + Ahmed Abo Amer El-sagher
void testHashTable();    // Ahmed Hazem Mohamed
void testSearching();    // Abdelrahman Ahmed Sayed
void testHospitalMap();  // Ibrahim Ahmed Mohamed
void testIntegration();  // Ibrahim Ahmed Mohamed

int runAllTests();       // returns the number of failed checks

#endif
