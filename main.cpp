#include "HospitalSystem.h"
#include "SystemTests.h"
#include <string>

// Owner: Ibrahim Ahmed Mohamed (integration / main menu)
// Run normally for the interactive menu, or with --test to run all tests and exit.
int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        return runSystemTests() == 0 ? 0 : 1;
    }
    HospitalSystem system;
    system.run();
    return 0;
}
