# Hospital Management System — Data Structures Project (C++)

New Ismailia National University · Data Structures 2026/2027

A hospital system built on data structures written by hand (no STL containers):
a queue for the waiting line, a heap for emergencies, a doubly linked list for doctors,
a stack for each patient's history, a BST to search by patient ID, a hash table to search
by National ID, and a graph for the hospital map.

| Part | Data structure | Lecture topics used |
|---|---|---|
| A. Patients | Circular queue (dynamic array) + linked queue | queueADT, circular array, never-full linked queue, waiting-time (servers / transaction time) |
| B. Emergency | Priority queue = max-heap in a dynamic array | heap, re-heapify, growing a dynamic array, sequential search |
| C. Doctors | Ordered doubly linked list | 4 insert cases, 4 delete cases, print / reversePrint, search, front / back, copy |
| D. Medical history | stackADT → array stack + linked stack | overflow / underflow, copy constructor, `operator=` |
| E. Patient search | binaryTreeType → bSearchTreeType | inheritance, protected root, in/pre/postorder, height, node & leaf count, copy tree, 4 delete cases |
| F. Patient records | Hash table: chaining + open addressing | h(X) = X mod HTSize, collisions, linear & quadratic probing, tombstones |
| Integration | hospitalSystem + hospital map graph | composition, adjacency list / matrix, DFS, BFS, shortest route |
| Shared | personType → patientType, doctorType | inheritance, overriding, virtual print, operator overloading, templates, sequential vs binary search |

## Run (VS Code / Code::Blocks / terminal)

**One file:** open `Hospital_Management_System.cpp` and press Run, or:
```
g++ -std=c++17 Hospital_Management_System.cpp -o hospital
./hospital            # runs every part and prints the results (87 checks)
./hospital --menu     # interactive hospital system
```

**Multi-file project:**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp tests/*.cpp -o hospital
```
or `cmake -S . -B build && cmake --build build`.

### بالعربي
- افتح `Hospital_Management_System.cpp` في VS Code واختار **Run Code**: هيشغّل كل جزء ويطبع نتيجته.
- عايز المشروع كله؟ دوس **Code ← Download ZIP**، أو `git clone https://github.com/zyadbdallh08-afk/Hospital-Management-System.git`

Team and files: [OWNERSHIP.md](OWNERSHIP.md) · What changed per member: [docs/CHANGES.md](docs/CHANGES.md)
