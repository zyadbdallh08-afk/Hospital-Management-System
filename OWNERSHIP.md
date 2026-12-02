# Team ownership

| # | Member | Part | Files |
|---|---|---|---|
| 01 | Fatma Metwally | A. Patients — Queue | `include/PatientQueue.h`, `src/PatientQueue.cpp`, `tests/TestQueue.cpp` |
| 02 | Abdulaziz Abdulrahman Hassan | B. Emergency — Heap (insert / remove / peek) | `include/EmergencyQueue.h`, `src/EmergencyQueue.cpp`, `tests/TestEmergency.cpp` (first half) |
| 03 | Abdulrahman mohamed ali | B. Emergency — Severity update | `src/EmergencySeverity.cpp`, `tests/TestEmergency.cpp` (second half) |
| 04 | Abdelrahman Roshdy Abdelsattar | C. Doctors — Doubly linked list | `include/DoctorList.h`, `src/DoctorList.cpp`, `tests/TestDoctorList.cpp` |
| 05 | Zeyad abdallah gamal | D. Medical history — Stack | `include/MedicalStack.h`, `src/MedicalStack.cpp`, `tests/TestStack.cpp` |
| 06 | Fatma tamer sobhy | E. BST — create / insert / search / destructor | `include/PatientBST.h`, `src/PatientBST.cpp` |
| 07 | Ahmed Abo Amer El-sagher | E. BST — delete / inorder traversal | `src/BSTOperations.cpp`, `tests/TestBST.cpp` |
| 08 | Ahmed Hazem Mohamed | F. Patient records — Hash table | `include/PatientHashTable.h`, `src/PatientHashTable.cpp`, `tests/TestHashTable.cpp` |
| 09 | Ibrahim Ahmed Mohamed | Integration / main menu | `main.cpp`, `include/HospitalSystem.h`, `src/HospitalSystem.cpp`, `CMakeLists.txt` |
| 10 | Abdelrahman Ahmed Sayed | Shared models / QA / report | `include/Models.h`, `include/Validation.h`, `src/Validation.cpp`, `include/SystemTests.h`, `tests/SystemTests.cpp`, `README.md`, `docs/` |

Shared headers `EmergencyQueue.h` and `PatientBST.h` belong to two members each — coordinate before changing them.

## Notes from merging (Dec 2026)

- Each member's code was moved into its own file without changing the logic. Duplicate copies were removed
  (for example `PatientBST.cpp` had its own copy of the delete/traversal code; the version in `BSTOperations.cpp` is kept).
- `PatientHashTable::searchRecord` now returns `std::optional<Patient>` (a copy) instead of `Patient*`,
  to match the other structures and to avoid a dangling pointer in `HospitalSystem::deletePatient`.
- `EmergencyQueue::findPatient` keeps its original `int` (-1 if missing) and is public, as used by the tests.
- `Validation.cpp` and `tests/SystemTests.cpp` were still TODO; a first version was written during the merge
  (14-digit National ID rule + integration tests). Member 10 should review and adjust them.
- Each test file keeps its own `check()` inside an unnamed namespace so the files can be linked together.
