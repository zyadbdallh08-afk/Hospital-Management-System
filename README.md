# Hospital Management System — Data Structures Project (C++17)

A console hospital system that uses six hand-written data structures to manage
normal patients, emergency patients, doctors, medical history, patient search and patient records.
No ready-made `std::queue`, `std::stack`, `std::priority_queue`, `std::list` or `std::unordered_map`
is used for the required structures.

| Section | Data structure | Key | Owner(s) |
|---|---|---|---|
| A. Patients | Circular queue (FIFO) | arrival order | Fatma Metwally |
| B. Emergency | Binary max-heap priority queue | severity, then arrival | Abdulaziz Abdulrahman Hassan, Abdulrahman mohamed ali |
| C. Doctors | Doubly linked list | doctor ID | Abdelrahman Roshdy Abdelsattar |
| D. Medical history | Stack (singly linked, one per patient) | newest visit on top | Zeyad abdallah gamal |
| E. Patient search | Binary search tree | patient ID | Fatma tamer sobhy, Ahmed Abo Amer El-sagher |
| F. Patient records | Hash table, separate chaining | National ID | Ahmed Hazem Mohamed |
| Integration / menu | `HospitalSystem` | — | Ibrahim Ahmed Mohamed |
| Models, validation, QA | `Models.h`, `Validation`, `SystemTests` | — | Abdelrahman Ahmed Sayed |

See [OWNERSHIP.md](OWNERSHIP.md) for the exact files of each member.

## ⚡ Quick start — one file, one click (الطريقة الأسهل)

The whole project (all members' parts + tests) is also merged into **one file**:
[`Hospital_Management_System.cpp`](Hospital_Management_System.cpp).
It runs every data structure demo and all 194 tests at once — no input needed.

**بالعربي — تشغّله إزاي:**
1. افتح الملف `Hospital_Management_System.cpp` هنا على GitHub ودوس على أيقونة التحميل ⬇ (Download raw file) فوق على اليمين.
2. افتح الملف في VS Code (لازم يكون عندك امتداد C/C++ و g++ يدعم C++17).
3. دوس السهم اللي جنب ▶ واختار **Run Code** — النتيجة هتطلع في Output على طول.
   - أو من الـ Terminal: `g++ -std=c++17 Hospital_Management_System.cpp -o hospital` وبعدين `./hospital`
   - المنيو التفاعلية: `./hospital --menu`

**عايز المشروع كله؟** دوس الزرار الأخضر **Code** ← **Download ZIP**، أو:
```
git clone https://github.com/zyadbdallh08-afk/Hospital-Management-System.git
```

## Project layout

```
main.cpp                 entry point (menu, or --test)
include/                 headers (one class per file)
src/                     implementations
tests/                   one test file per data structure + integration tests
docs/                    assignment, team guide, and each member's report
CMakeLists.txt
```

## Build and run

**Option 1 — g++ (MinGW on Windows, or Linux/macOS):**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp tests/*.cpp -o hospital
./hospital            # interactive menu   (Windows: .\hospital.exe)
./hospital --test     # run all tests and exit
```

**Option 2 — CMake:**
```
cmake -S . -B build
cmake --build build
./build/hospital      # Windows (Visual Studio): build\Debug\hospital.exe
```

**Option 3 — Visual Studio:** File → Open → Folder… → pick this folder (it reads `CMakeLists.txt`), then run `hospital.exe`.

## Main menu

```
1. Normal patients       (queue: join, call next, front, back, count + estimated wait)
2. Emergency patients    (heap: join with severity, call highest, peek, update severity)
3. Doctors               (doubly linked list: add, remove, list forward / backward)
4. Medical history       (stack: record visit, latest visit, remove latest, full history)
5. Search by patient ID  (BST: search, list in ID order)
6. Search by national ID (hash table)
7. Register patient      (inserts into BST + hash table together)
8. Delete patient        (removes from BST + hash table + history)
9. Run system tests
0. Exit
```

Typical flow: register patient (7) → add doctor (3) → join a queue (1 or 2) → call the patient →
record the visit in Medical history (4).

## Rules the system follows

- Patient ID is unique (BST) and National ID is unique (hash table); both are updated together, and a failed step is rolled back.
- National ID must be exactly 14 digits (leading zeros are kept). Patient ID must be positive.
- A patient can wait in only one queue at a time, and cannot be deleted while waiting or in consultation.
- A visit can only be recorded after the patient was called from a queue, and the doctor must exist.
- Emergency: Critical is served before Normal; same severity → earlier arrival first.
- Estimated wait = patients waiting × minutes per patient.

## Tests

`./hospital --test` (or menu 9) runs every section and prints a summary. Current result:

```
Queue: 33 passed, 0 failed
Emergency: 35 passed, 0 failed
DoctorList: 26 passed, 0 failed
Stack: 22 passed, 0 failed
BST: 30 passed, 0 failed
HashTable: 32 passed, 0 failed
Integration: 16 passed, 0 failed
TOTAL: 194 passed, 0 failed
```

## Team workflow on GitHub

1. Clone: `git clone <repo-url>` then build as above.
2. Work on your own files only (see OWNERSHIP.md). Create a branch: `git checkout -b your-name`.
3. Before you push, build and run `./hospital --test` — everything must still pass.
4. Push your branch and open a Pull Request. Changes to shared files (`Models.h`, `HospitalSystem.*`, `CMakeLists.txt`) need a teammate's review.

Deadline: PDF report uploaded on Teams by the team leader — 11 Dec 2026.
