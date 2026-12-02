#include "Validation.h"
#include <cctype>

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
