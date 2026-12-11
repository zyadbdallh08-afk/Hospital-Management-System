# What changed for each member (December 2026 update)

The code was rewritten to follow the course lectures (Dr. Iman Mostafa, Lec 1–10).
The standard library containers (`std::vector`, `std::optional`, `std::map`) were removed.
Every structure is now built by hand with templates, dynamic arrays (`new` / `delete[]`) and nodes,
as in the lectures. All 87 checks pass.

اتكتب الكود من جديد بنفس أسلوب محاضرات الدكتورة: Templates و Dynamic Arrays و Nodes بالـ pointers، ومن غير
`vector` أو `optional` أو `map`. كل جزء ليه اختبار بيطبع نتيجته في `main`.

---

### 01 · Fatma Metwally — A. Queue
- **Added:** `queueADT` (abstract class), `queueType` = circular queue on a dynamic array (`queueFront`, `queueRear`, `count`, `maxQueueSize`), and `linkedQueueType` (never full). `destroyQueue` frees the array and sets the pointer to `nullptr`. Waiting time now uses the simulation terms: servers (doctors) × transaction time.
- **Why:** Lec 8 (array queue, circular array fix, linked queue, simulation) and Lec 4 (dynamic arrays, dangling pointers).
- **بالعربي:** اتعملت الـ Queue بـ Circular Array زي المحاضرة، واتضافت نسخة Linked مش بتتملي أبدًا. وحساب وقت الانتظار بقى بعدد الدكاترة (servers) ووقت الكشف (transaction time).

### 02 · Abdulaziz Abdulrahman Hassan — B. Heap (insert / remove / peek)
- **Added:** the heap is now a dynamic array that doubles when full (`grow()`); `peekPriority()`; ties keep arrival order.
- **Why:** Lec 8 says a priority queue is best built as a tree-like structure (heap); Lec 4 dynamic arrays.
- **بالعربي:** الـ Heap بقى Dynamic Array بيكبر لوحده لما يتملي، والمريضين اللي ليهم نفس الأولوية بيتخدموا بترتيب الوصول.

### 03 · Abdulrahman mohamed ali — B. Update severity
- **Added:** `findItem` is a sequential search (the heap is not sorted); `updatePriority` + `reHeapify` move the node up or down. Insert uses `findItem` to stop duplicates.
- **Why:** project sheet ("update severity and re-heapify") and Lec 9 (sequential search).
- **بالعربي:** البحث عن المريض جوه الـ Heap بقى Sequential Search زي محاضرة 9، وبعد تغيير الحالة الـ Heap بيتظبط تاني لفوق أو لتحت.

### 04 · Abdelrahman Roshdy Abdelsattar — C. Doubly Linked List
- **Added:** ordered insert with the 4 cases, delete with its cases, `search`, `length`, `front`/`back` (with `assert`), `print`/`reversePrint`, `isEmptyList`, `destroy`, copy constructor and `operator=`. Now a template, so it works for doctors and for ints in the tests.
- **Why:** Lec 6–7 list exactly these operations and the 4 insertion cases.
- **بالعربي:** الإضافة بقت مرتبة بالـ ID وفيها الـ 4 حالات بتوع المحاضرة، والحذف كمان بحالاته، واتضاف search و length و front/back.

### 05 · Zeyad abdallah gamal — D. Stack
- **Added:** `stackADT` (abstract), `stackType` (array: `stackTop`, `maxStackSize`, overflow / underflow) and `linkedStackType` (used for each patient's history). Copy constructor and `operator=` for both. `printStack` takes the stack by value, so it prints a copy and the real history is untouched.
- **Why:** Lec 7 (array stack) and Lec 8 (linked stack: "isFullStack does not apply").
- **بالعربي:** بقى فيه نسختين من الـ Stack: Array و Linked، والاتنين وارثين من `stackADT`. التاريخ الطبي بيستخدم النسخة الـ Linked، والطباعة بتشتغل على نسخة عشان التاريخ الأصلي ما يتمسحش.

### 06 · Fatma tamer sobhy — E. Binary tree + BST insert / search
- **Added:** base class `binaryTreeType` with protected `root`: `isEmpty`, `treeHeight`, `treeNodeCount`, `treeLeavesCount`, `destroyTree`, copy tree (copy constructor and `operator=`). `bSearchTreeType` inherits from it. `search` returns a pointer to the stored patient.
- **Why:** Lec 10 lists these operations and says the BST "can inherit all of these operations from the binary tree"; Lec 3 (protected members).
- **بالعربي:** اتعمل كلاس Binary Tree أساسي فيه الارتفاع وعدد العُقد والأوراق والنسخ، والـ BST بيورث منه زي ما المحاضرة قالت.

### 07 · Ahmed Abo Amer El-sagher — E. Traversals + delete
- **Added:** preorder and postorder next to inorder. Delete now follows the lecture's 4 cases (leaf, no left, no right, two children → replaced by the largest key of the left subtree).
- **Why:** Lec 10 (three traversals and the 4 delete cases).
- **بالعربي:** اتضاف preorder و postorder، والحذف بقى بالـ 4 حالات بتوع المحاضرة.

### 08 · Ahmed Hazem Mohamed — F. Hash table
- **Added:** hash function = National ID mod HTSize (as in the lecture). Chaining stays the main table and each record now also holds the patient's visit history. New `probingHashTable`: open addressing with linear or quadratic probing and tombstones for delete. The tests use the lecture's own examples (12, 22, 32 and 89, 18, 49, 58).
- **Why:** Lec 9 (hash function, collisions, linear / quadratic probing, primary clustering, tombstones, chaining).
- **بالعربي:** دالة الـ Hash بقت mod زي المحاضرة، واتضاف Open Addressing بـ Linear و Quadratic Probing وعلامة الحذف (Tombstone)، والاختبار بيستخدم نفس أمثلة المحاضرة.

### 09 · Ibrahim Ahmed Mohamed — Integration + hospital map
- **Added:** `hospitalSystem` has a queue, a heap, a list, a BST, a hash table and a map (composition). The emergency queue is served before the waiting line. Search by ID goes BST → National ID → hash table → history. New hospital map (graph): adjacency lists, adjacency matrix as a dynamic 2D array, DFS, BFS (uses the linked queue), shortest route (uses the linked stack). The menu is shorter and simpler.
- **Why:** Lec 3 (composition), Lec 10 (graphs, DFS, BFS), Lec 4 (dynamic 2D arrays); the project objective mentions hospital resources.
- **بالعربي:** اتضافت خريطة للمستشفى بالـ Graph فيها DFS و BFS وأقصر طريق بين قسمين، وبتستخدم الـ Queue والـ Stack بتوع الفريق.

### 10 · Abdelrahman Ahmed Sayed — Models, searching, testing
- **Added:** `personType` base class; `patientType` and `doctorType` inherit it, redefine `print()` and call `personType::print()`; constructors use the initializer list; operators `== != < > >=` and `<<`. New `seqSearch` / `binarySearch` that count comparisons (1024 IDs: 1024 vs 21). One shared `check()` and one test function per member, all called from `main`.
- **Why:** Lec 3 (inheritance, overriding, base constructor, operator overloading), Lec 4 (templates), Lec 9 (sequential vs binary search analysis), and the project sheet ("each part tested in main").
- **بالعربي:** المريض والدكتور بقوا وارثين من `personType`، واتعمل Operator Overloading، واتضافت مقارنة بين Sequential و Binary Search بعدد المقارنات.

---

Not used on purpose: circular linked list and the postfix calculator (Lec 7–8). They don't fit any part of the hospital system.
