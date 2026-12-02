#pragma once
#include <string>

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
