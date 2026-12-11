// Hospital Management System - Data Structures project, NINU 2026/2027
// main runs every part and prints its results. Run with --menu for the interactive system.

#include "HospitalSystem.h"
#include "SystemTests.h"
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--menu") {
        hospitalSystem hospital;
        hospital.loadSampleData();
        hospital.run();
        return 0;
    }
    return runAllTests() == 0 ? 0 : 1;
}
