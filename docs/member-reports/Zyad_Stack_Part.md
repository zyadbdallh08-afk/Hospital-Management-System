# جزء زياد عبد الله جمال: Medical History باستخدام Stack

**Hospital Management System · Member 05 · C++17**

الملف ده فيه كل حاجة في مكان واحد: المطلوب، والكود كامل لكل ملف، وشرح كل جزء، وطريقة التشغيل، والنتيجة، وأسئلة المناقشة.

---

## الفهرس

1. المطلوب مني
2. الفكرة ببساطة
3. الملف الأول: `include/MedicalStack.h` (الكود + الشرح)
4. الملف التاني: `src/MedicalStack.cpp` (الكود + الشرح)
5. الملف التالت: `tests/TestStack.cpp` (الكود + الشرح)
6. أحط الملفات فين وأشغلها إزاي
7. النتيجة الفعلية
8. الربط مع باقي السيستم
9. التعقيد الزمني
10. أسئلة متوقعة في المناقشة
11. فقرة جاهزة للتقرير (English)

---

## 1. المطلوب مني

من ملف التقسيم (OWNERSHIP.md و Team_Guide.pdf):

- **المسؤولية:** Patient Medical History باستخدام **Stack**.
- **الدوال المطلوبة:** `push(record)` · `pop()` · `peek()` · `isEmpty()`
- **الاختبار المطلوب:** إضافة زيارتين، والتأكد إن آخر زيارة هي أول واحدة تطلع، واختبار Stack فاضية، واستقلال سجل كل مريض.
- **الملفات:** `include/MedicalStack.h` · `src/MedicalStack.cpp` · `tests/TestStack.cpp`
- **قاعدة مهمة:** ممنوع نستخدم `std::stack` الجاهزة، لازم نبنيها بإيدينا.

---

## 2. الفكرة ببساطة

كل مريض ليه **تاريخ طبي**، يعني الزيارات اللي عملها. والدكتور عايز يشوف **آخر زيارة الأول**.

ده بالظبط شغل الـ **Stack**: **LIFO = Last In, First Out**، آخر حاجة دخلت هي أول حاجة تطلع، زي رصّة الأطباق.

**بنيتها إزاي؟** بـ **Singly Linked List**:

- كل زيارة جوه **Node** فيه `record` (بيانات الزيارة) و `next` (بيشاور على اللي تحته).
- `top_` بيشاور على أعلى Node، يعني آخر زيارة.
- `count_` بيعد الزيارات.

```
top_ ──► [ 20 Nov | Back pain ] ──► [ 01 Nov | Flu ] ──► nullptr
           (latest visit)              (oldest visit)
```

**ليه Linked List مش Array؟** الإضافة والحذف بيحصلوا من فوق بس، والـ Linked List بتعملهم في O(1) من غير حد أقصى ومن غير resize.

---

## 3. الملف الأول: `include/MedicalStack.h`

ده الـ **Header**: بيعرّف شكل الكلاس والدوال من غير تنفيذها.

```cpp
#pragma once
#include "Models.h"
#include <optional>
#include <ostream>

// Owner: Zeyad abdallah gamal
// Medical history of ONE patient, stored as a stack (LIFO).
// The newest visit is always on top, so it is the first one we see.
// Built on a singly linked list: the head of the list is the top of the stack.
class MedicalStack {
public:
    MedicalStack() = default;
    ~MedicalStack();

    // The system keeps one stack per patient inside a std::map,
    // so the stack has to be safely copyable and movable.
    MedicalStack(const MedicalStack& other);
    MedicalStack& operator=(const MedicalStack& other);
    MedicalStack(MedicalStack&& other) noexcept;
    MedicalStack& operator=(MedicalStack&& other) noexcept;

    void push(const VisitRecord& record);
    std::optional<VisitRecord> pop();
    std::optional<VisitRecord> peek() const;
    bool isEmpty() const;

    int size() const;
    void clear();
    void print(std::ostream& out) const;   // newest visit first, does not change the stack

private:
    struct Node {
        VisitRecord record;
        Node* next;
    };

    Node* top_ = nullptr;
    int count_ = 0;

    void copyFrom(const MedicalStack& other);
};
```

### الشرح
| الجزء | معناه |
|---|---|
| `#pragma once` | يمنع إن الملف يتضاف مرتين |
| `#include "Models.h"` | علشان نستخدم `VisitRecord` المشترك مع الفريق (patientID, doctorID, date, diagnosis, treatment) |
| `std::optional` | علشان `pop` و `peek` يرجعوا "مفيش حاجة" (`nullopt`) لو الـ Stack فاضية بدل crash |
| `~MedicalStack()` | الـ Destructor، بيمسح كل الـ Nodes لما الـ Stack تخلص |
| Copy Constructor و `operator=` | علشان النسخ يبقى **Deep Copy** (كل Node يتنسخ لوحده) |
| Move Constructor و Move `operator=` | نقل الـ Stack من غير نسخ، بناخد الـ pointer بس |
| `push / pop / peek / isEmpty` | الـ 4 دوال المطلوبة في التقسيمة |
| `size / clear / print` | دوال زيادة مفيدة: العدد، والمسح، والطباعة للمنيو |
| `struct Node` | الـ Node بتاع الـ Linked List: الزيارة + pointer للي تحتها |
| `top_` و `count_` | أعلى الـ Stack وعدد الزيارات. بيبدأوا `nullptr` و 0 |
| `copyFrom` | دالة مساعدة private بتعمل النسخ، بيستخدمها الـ Copy Constructor والـ `operator=` |

---

## 4. الملف التاني: `src/MedicalStack.cpp`

ده **التنفيذ** الفعلي لكل دالة.

```cpp
#include "MedicalStack.h"

// Owner: Zeyad abdallah gamal

MedicalStack::~MedicalStack() {
    clear();
}

MedicalStack::MedicalStack(const MedicalStack& other) {
    copyFrom(other);
}

MedicalStack& MedicalStack::operator=(const MedicalStack& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

MedicalStack::MedicalStack(MedicalStack&& other) noexcept
    : top_(other.top_), count_(other.count_) {
    other.top_ = nullptr;
    other.count_ = 0;
}

MedicalStack& MedicalStack::operator=(MedicalStack&& other) noexcept {
    if (this != &other) {
        clear();
        top_ = other.top_;
        count_ = other.count_;
        other.top_ = nullptr;
        other.count_ = 0;
    }
    return *this;
}

// O(1): the new node becomes the top and points to the old top.
void MedicalStack::push(const VisitRecord& record) {
    top_ = new Node{record, top_};
    count_++;
}

// O(1): take the top record, move top down one node, free the old node.
std::optional<VisitRecord> MedicalStack::pop() {
    if (isEmpty()) {
        return std::nullopt;
    }
    Node* oldTop = top_;
    VisitRecord record = oldTop->record;
    top_ = oldTop->next;
    delete oldTop;
    count_--;
    return record;
}

// O(1): look at the top record without removing it.
std::optional<VisitRecord> MedicalStack::peek() const {
    if (isEmpty()) {
        return std::nullopt;
    }
    return top_->record;
}

bool MedicalStack::isEmpty() const {
    return top_ == nullptr;
}

int MedicalStack::size() const {
    return count_;
}

// O(n): free every node.
void MedicalStack::clear() {
    while (top_ != nullptr) {
        Node* next = top_->next;
        delete top_;
        top_ = next;
    }
    count_ = 0;
}

void MedicalStack::print(std::ostream& out) const {
    if (isEmpty()) {
        out << "No visits recorded.\n";
        return;
    }
    int number = 1;
    for (Node* current = top_; current != nullptr; current = current->next) {
        const VisitRecord& v = current->record;
        out << number++ << ". " << v.date
            << " | Doctor " << v.doctorID
            << " | Diagnosis: " << v.diagnosis
            << " | Treatment: " << v.treatment << '\n';
    }
}

// Deep copy that keeps the same order (top stays top).
// We walk the other list from top to bottom and append at the tail of ours.
void MedicalStack::copyFrom(const MedicalStack& other) {
    Node* tail = nullptr;
    for (Node* current = other.top_; current != nullptr; current = current->next) {
        Node* node = new Node{current->record, nullptr};
        if (tail == nullptr) {
            top_ = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }
    count_ = other.count_;
}
```

### الشرح دالة دالة

**`~MedicalStack()` (Destructor)**
بيندَه `clear()` علشان يمسح كل الـ Nodes اللي اتعملت بـ `new`. من غيره هيبقى فيه **memory leak**.

**Copy Constructor و Copy `operator=`**
بيعملوا نسخة جديدة كاملة. الـ `operator=` بيتأكد الأول إن `this != &other` (علشان لو حد كتب `a = a` مايمسحش نفسه)، وبعدين يمسح القديم وينسخ.
**ليه مهم؟** لو ماكتبناهمش، C++ هتنسخ الـ pointer بس، فالنسختين هيشاوروا على نفس الـ Nodes. أول ما واحدة تتمسح، التانية هتشاور على memory اتمسحت ويحصل crash.

**Move Constructor و Move `operator=`**
بدل النسخ، بناخد `top_` و `count_` من الـ Stack التانية ونخليها فاضية (`nullptr` و 0). أسرع، ومفيش Node بيتنسخ. القواعد دي اسمها **Rule of Five**.

**`push(record)`** → O(1)
```cpp
top_ = new Node{record, top_};
count_++;
```
بنعمل Node جديد، الـ `next` بتاعه هو الـ top القديم، وبعدين الـ Node الجديد يبقى هو الـ top.

**`pop()`** → O(1)

- لو فاضية: ترجع `std::nullopt`.
- غير كده: تحفظ الـ Node اللي فوق، وتاخد الزيارة اللي فيه، وتنزل الـ top للي تحته، وتمسح الـ Node القديم بـ `delete`، وتنقص العدد، وترجع الزيارة.

**`peek()`** → O(1)
ترجع الزيارة اللي فوق **من غير ما تشيلها**. لو فاضية ترجع `nullopt`.

**`isEmpty()`** → O(1)
ترجع `true` لو `top_ == nullptr`.

**`size()`** → O(1)
ترجع `count_`.

**`clear()`** → O(n)
تلف على كل الـ Nodes من فوق لتحت وتمسحهم واحد واحد، وفي الآخر `count_ = 0`.

**`print(out)`** → O(n)
تطبع كل الزيارات من الأحدث للأقدم، مرقمة، **من غير ما تغير الـ Stack**. لو فاضية تطبع "No visits recorded."

**`copyFrom(other)`** → O(n)
بتلف على الـ Stack التانية من فوق لتحت، وكل Node تعمل منه نسخة وتضيفها **في آخر** الليستة الجديدة (باستخدام `tail`). كده الترتيب يفضل زي ما هو، والـ top يفضل top.

---

## 5. الملف التالت: `tests/TestStack.cpp`

ده ملف **الاختبارات**. بيتشغل من الـ Main Menu اختيار 9.

```cpp
#include "SystemTests.h"
#include "MedicalStack.h"
#include <iostream>
#include <map>
#include <string>

// Owner: Zeyad abdallah gamal
// Tests: LIFO order, empty pop/peek, independent history per patient, copies.

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        passed++;
        std::cout << "  PASS: " << name << '\n';
    } else {
        failed++;
        std::cout << "  FAIL: " << name << '\n';
    }
}

VisitRecord makeVisit(int patientID, int doctorID, const std::string& date,
                      const std::string& diagnosis) {
    return VisitRecord{patientID, doctorID, date, diagnosis, "Treatment for " + diagnosis};
}

} // namespace

void testStack() {
    passed = 0;
    failed = 0;
    std::cout << "--- Stack (Medical History) tests ---\n";

    // 1) Empty stack
    MedicalStack empty;
    check(empty.isEmpty(), "new stack is empty");
    check(empty.size() == 0, "new stack has size 0");
    check(!empty.peek().has_value(), "peek on empty stack returns nullopt");
    check(!empty.pop().has_value(), "pop on empty stack returns nullopt");
    check(empty.isEmpty(), "stack is still empty after failed pop");

    // 2) Two visits: the last visit comes out first (LIFO)
    MedicalStack history;
    history.push(makeVisit(1, 10, "2026-11-01", "Flu"));
    history.push(makeVisit(1, 11, "2026-11-20", "Back pain"));
    check(!history.isEmpty(), "stack is not empty after two pushes");
    check(history.size() == 2, "size is 2 after two pushes");

    auto top = history.peek();
    check(top.has_value() && top->diagnosis == "Back pain", "peek shows the latest visit");
    check(history.size() == 2, "peek does not remove anything");

    auto first = history.pop();
    check(first.has_value() && first->date == "2026-11-20", "first pop returns the latest visit");
    auto second = history.pop();
    check(second.has_value() && second->date == "2026-11-01", "second pop returns the older visit");
    check(history.isEmpty(), "stack is empty after popping everything");
    check(!history.pop().has_value(), "extra pop returns nullopt");

    // 3) Every patient has an independent history (same idea as histories_ in HospitalSystem)
    std::map<int, MedicalStack> histories;
    histories[1].push(makeVisit(1, 10, "2026-11-02", "Cold"));
    histories[2].push(makeVisit(2, 12, "2026-11-03", "Fracture"));
    histories[2].push(makeVisit(2, 12, "2026-11-10", "Follow-up"));
    check(histories[1].size() == 1, "patient 1 has 1 visit");
    check(histories[2].size() == 2, "patient 2 has 2 visits");
    histories[2].pop();
    check(histories[1].peek()->diagnosis == "Cold", "popping patient 2 does not touch patient 1");
    check(histories[2].peek()->diagnosis == "Fracture", "patient 2 top is now the older visit");

    // 4) A copy is a separate stack with the same order
    MedicalStack original;
    original.push(makeVisit(3, 10, "2026-10-01", "A"));
    original.push(makeVisit(3, 10, "2026-10-02", "B"));
    MedicalStack copy = original;
    copy.pop();
    check(original.size() == 2, "changing the copy does not change the original");
    check(original.peek()->diagnosis == "B", "original keeps its top after copy");
    check(copy.peek()->diagnosis == "A", "copy keeps the same order");

    // 5) clear() frees everything and the stack is usable again
    original.clear();
    check(original.isEmpty() && original.size() == 0, "clear empties the stack");
    original.push(makeVisit(3, 10, "2026-12-01", "C"));
    check(original.peek()->diagnosis == "C", "stack works again after clear");

    std::cout << "Stack tests: " << passed << " passed, " << failed << " failed\n";
}
```

### الشرح

- **`check(condition, name)`**: دالة صغيرة، لو الشرط صح تطبع `PASS` ولو غلط تطبع `FAIL`، وبتعد الناجح والفاشل. (المطلوب من الفريق إن الاختبار يفشل فعلًا لو النتيجة غلط، مش يطبع SKIPPED.)
- **`makeVisit(...)`**: بتعمل زيارة وهمية بسرعة للاختبار (بيانات وهمية بس زي ما الـ guide بيقول).
- **`namespace { }`** (من غير اسم): بيخلي `check` و `makeVisit` والعدادات خاصين بالملف ده بس، علشان مايتعارضوش مع أسماء في ملفات اختبار تانية.

**مجموعات الاختبار الخمسة:**

1. **Stack فاضية:** `isEmpty` بترجع true، والحجم 0، و `peek` و `pop` بيرجعوا `nullopt` من غير crash.
2. **LIFO:** زيارة 1 Nov وبعدها 20 Nov. أول `pop` يرجع 20 Nov وتاني `pop` يرجع 1 Nov. و `peek` مابيشيلش حاجة.
3. **استقلال كل مريض:** `map` فيها مريضين. لما نشيل من مريض 2، مريض 1 مايتأثرش.
4. **النسخ:** نسخة من Stack، نغير فيها، والأصل يفضل زي ما هو وبنفس الترتيب.
5. **clear:** تفضّي الـ Stack، وبعدها نقدر نستخدمها تاني عادي.

---

## 6. أحط الملفات فين وأشغلها إزاي

**1) حط الملفات مكان القديمة:**
```
Hospital_Management_System/
├── include/MedicalStack.h     <- replace
├── src/MedicalStack.cpp       <- replace
└── tests/TestStack.cpp        <- replace
```
أو خد `Hospital_Management_System_with_Stack.zip` اللي فيه المشروع كامل جاهز.

**2) اعمل build:**
```
cmake -S . -B build
cmake --build build --config Debug
```
أو بـ MinGW في VS Code:
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp tests/*.cpp -o hospital.exe
.\hospital.exe
```

**3) شغّل:** اختار `9` (Run tests). هتلاقي نتيجة الـ Stack وسط باقي الأجزاء، اللي لسه SKIPPED لحد ما أصحابها يخلصوا. خد **screenshot** للنتيجة دي علشان التقرير.

---

## 7. النتيجة الفعلية

```
--- Stack (Medical History) tests ---
  PASS: new stack is empty
  PASS: new stack has size 0
  PASS: peek on empty stack returns nullopt
  PASS: pop on empty stack returns nullopt
  PASS: stack is still empty after failed pop
  PASS: stack is not empty after two pushes
  PASS: size is 2 after two pushes
  PASS: peek shows the latest visit
  PASS: peek does not remove anything
  PASS: first pop returns the latest visit
  PASS: second pop returns the older visit
  PASS: stack is empty after popping everything
  PASS: extra pop returns nullopt
  PASS: patient 1 has 1 visit
  PASS: patient 2 has 2 visits
  PASS: popping patient 2 does not touch patient 1
  PASS: patient 2 top is now the older visit
  PASS: changing the copy does not change the original
  PASS: original keeps its top after copy
  PASS: copy keeps the same order
  PASS: clear empties the stack
  PASS: stack works again after clear
Stack tests: 22 passed, 0 failed
```
اتجرب بـ g++ و C++17 مع AddressSanitizer: مفيش memory leak ولا أخطاء ذاكرة.

---

## 8. الربط مع باقي السيستم

في `HospitalSystem.h` (ملف إبراهيم، مسؤول الدمج):
```cpp
std::map<int, MedicalStack> histories_;
```
يعني كل `patientID` ليه Stack خاصة بيه. الـ `map` مجرد فهرس يوصلنا لـ Stack المريض، لكن الـ Stack نفسها متبنية بإيدينا.

- **لما المريض يخلص الكشف:**
```cpp
histories_[visit.patientID].push(visit);
```

- **لعرض التاريخ الطبي (اختيار 4 في المنيو):**
```cpp
histories_[id].print(std::cout);
```

- **آخر زيارة بس:**
```cpp
auto last = histories_[id].peek();
if (last) std::cout << last->diagnosis;
```

**ملاحظة لإبراهيم:** الـ 4 دوال الأصلية بنفس التوقيع بالظبط، وضفت `size()` و `clear()` و `print()` بس، فمفيش حاجة عنده هتتكسر.

---

## 9. التعقيد الزمني

| العملية | الوقت | ليه |
|---|---|---|
| `push` | O(1) | بنضيف فوق على طول |
| `pop` | O(1) | بنشيل من فوق على طول |
| `peek` | O(1) | بنبص على `top_` بس |
| `isEmpty` | O(1) | مقارنة واحدة |
| `size` | O(1) | محفوظ في `count_` |
| `clear` / `print` / النسخ | O(n) | لازم نلف على كل الزيارات |
| **المساحة** | O(n) | Node لكل زيارة |

---

## 10. أسئلة متوقعة في المناقشة

**ليه Stack ومش Queue؟**
لأن المطلوب آخر زيارة تظهر الأول (LIFO). الـ Queue بتطلّع الأقدم الأول (FIFO).

**ليه Linked List ومش Array؟**
مفيش حد أقصى للزيارات، والإضافة والحذف من فوق O(1) من غير resize.

**إيه اللي يحصل لو عملت pop على Stack فاضية؟**
ترجع `std::nullopt` من غير crash، وده اتفاق الفريق في الـ README.

**إزاي اتأكدت إن مفيش memory leak؟**
كل `new` في `push` قصاده `delete` في `pop` أو `clear`، والـ Destructor بيندَه `clear`. واتجرب بـ AddressSanitizer.

**ليه كتبت Copy Constructor؟**
علشان الـ Stacks متخزنة في `std::map`. من غيره النسختين هيشاوروا على نفس الـ Nodes ويحصل crash لما واحدة تتمسح.

**ليه مش `std::stack`؟**
المشروع طالب نبني الـ Data Structures بنفسنا.

**ليه كل مريض ليه Stack لوحده؟**
علشان التاريخ الطبي بتاع مريض مايتخلطش بتاع مريض تاني، وده متجرب في الاختبار رقم 3.

**إيه فرق `peek` عن `pop`؟**
`peek` بتبص بس، و `pop` بتبص وتشيل.

---

## 11. فقرة جاهزة للتقرير (Section 8. Stack)

> **Patient Medical History (Stack).** Each patient's medical history is stored in a custom stack implemented as a singly linked list, where the head node is the top of the stack, so the latest visit is always returned first (LIFO). `push`, `pop`, `peek` and `isEmpty` run in O(1) time; `pop` and `peek` on an empty stack return `std::nullopt` instead of failing. The class follows the Rule of Five (destructor, deep copy and move operations), so every patient owns an independent history inside the system's `std::map<int, MedicalStack>` without shared nodes or memory leaks. Twenty-two automated checks cover the empty stack, LIFO order, independence between patients, copying and clearing, and all of them pass.
