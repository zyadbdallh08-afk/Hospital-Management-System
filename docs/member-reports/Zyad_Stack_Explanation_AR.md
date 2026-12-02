# شرح جزئي: Patient Medical History باستخدام Stack

**الاسم:** زياد عبد الله جمال (Member 05)
**الملفات:** `include/MedicalStack.h` · `src/MedicalStack.cpp` · `tests/TestStack.cpp`

---

## 1. الفكرة ببساطة

كل مريض عنده **تاريخ طبي**، يعني قايمة بالزيارات اللي عملها عند الدكاترة.
المطلوب إن **آخر زيارة تظهر الأول**، وده بالظبط شغل الـ **Stack**:

> **LIFO = Last In, First Out**، آخر حاجة دخلت هي أول حاجة تطلع.

زي رصّة الأطباق: آخر طبق تحطه فوق هو أول طبق تشيله.

وكل مريض ليه **Stack مستقلة خاصة بيه**، فلو شلت زيارة من مريض، مريض تاني مايتأثرش.

---

## 2. أنا بنيت الـ Stack إزاي؟

ماستخدمتش `std::stack` ولا `std::vector`، لأن المطلوب إننا نبني الـ Data Structure بإيدينا.
بنيتها بـ **Singly Linked List**:

- كل زيارة متخزنة في **Node** فيه حاجتين: الـ `record` (بيانات الزيارة) و `next` (بيشاور على الـ Node اللي تحته).
- عندي pointer اسمه `top_` بيشاور على **أعلى Node**، يعني آخر زيارة.
- وعندي `count_` بيعد الزيارات علشان أعرف الحجم من غير ما ألف على الليستة.

```
top_ ──► [ 20 Nov | Back pain ] ──► [ 01 Nov | Flu ] ──► nullptr
          (آخر زيارة)                 (أقدم زيارة)
```

**ليه Linked List مش Array؟** لأن الإضافة والحذف بيحصلوا من فوق بس، والـ Linked List بتعمل ده في O(1) من غير ما يبقى فيه حد أقصى لعدد الزيارات ومن غير ما نعمل resize.

---

## 3. شرح كل دالة

| الدالة | بتعمل إيه | التعقيد |
|---|---|---|
| `push(record)` | بتعمل Node جديد، تخليه يشاور على الـ top القديم، وتخليه هو الـ top الجديد | O(1) |
| `pop()` | لو فاضية ترجع `nullopt`. غير كده تاخد الزيارة اللي فوق، تنزل الـ top خطوة، وتمسح الـ Node القديم بـ `delete` | O(1) |
| `peek()` | ترجع الزيارة اللي فوق **من غير ما تشيلها**. لو فاضية ترجع `nullopt` | O(1) |
| `isEmpty()` | ترجع `true` لو `top_ == nullptr` | O(1) |
| `size()` | ترجع عدد الزيارات | O(1) |
| `clear()` | تلف على كل الـ Nodes وتمسحهم | O(n) |
| `print(out)` | تطبع كل الزيارات من الأحدث للأقدم من غير ما تغير الـ Stack (مفيدة لمسؤول الـ Main Menu في اختيار 4) | O(n) |

### ليه `std::optional`؟
علشان لو عملنا `pop` أو `peek` على Stack فاضية، مانرجعش زيارة وهمية ولا نعمل crash. بنرجع `std::nullopt` يعني "مفيش حاجة"، وده الاتفاق اللي في الـ README للفريق كله.

### حكاية الـ push بالتفصيل
```cpp
top_ = new Node{record, top_};
count_++;
```
السطر ده بيعمل Node جديد، الـ `next` بتاعه هو الـ top القديم، وبعدين الـ top بقى هو الـ Node الجديد. كده آخر زيارة بقت فوق.

### حكاية الـ pop بالتفصيل
```cpp
Node* oldTop = top_;
VisitRecord record = oldTop->record;
top_ = oldTop->next;
delete oldTop;
count_--;
return record;
```
بنحفظ الـ Node اللي فوق، ناخد بياناته، ننزل الـ top للي تحته، وبعدين نمسح القديم علشان مايبقاش فيه memory leak.

---

## 4. ليه فيه Destructor و Copy Constructor؟ (سؤال متوقع في المناقشة)

إحنا بنستخدم `new` علشان نعمل Nodes، فلازم نمسحهم بنفسنا:

- **Destructor** (`~MedicalStack`): بيندَه `clear()` فيمسح كل الـ Nodes لما الـ Stack تخلص. ده بيمنع الـ memory leak.
- **Copy Constructor و Copy Assignment**: الـ `HospitalSystem` بيخزن Stack لكل مريض جوه `std::map<int, MedicalStack>`. لو نسخنا Stack من غير ما نكتب دول، النسختين هيشاوروا على **نفس الـ Nodes**، ولما واحدة تتمسح التانية هتشاور على memory اتمسحت (crash). علشان كده عملت **Deep Copy**: كل Node بيتنسخ لوحده وبنفس الترتيب.
- **Move Constructor و Move Assignment**: لو الـ Stack بتتنقل (مش بتتنسخ)، بناخد الـ pointer بس ونصفّر القديم. أسرع ومن غير نسخ.

ده اسمه **Rule of Five** في C++.

---

## 5. الربط مع باقي السيستم

في `HospitalSystem.h` موجود:
```cpp
std::map<int, MedicalStack> histories_;
```
يعني كل `patientID` ليه `MedicalStack` خاصة بيه. لما المريض يخلص الكشف، مسؤول الدمج (إبراهيم) يعمل:
```cpp
histories_[visit.patientID].push(visit);
```
ولعرض التاريخ الطبي في اختيار 4:
```cpp
histories_[id].print(std::cout);
```
الـ `map` هنا مجرد فهرس بيوصّلنا للـ Stack بتاعة المريض، لكن الـ Stack نفسها متبنية بإيدينا.

**ملاحظة لإبراهيم:** ضفت `size()` و `clear()` و `print()` زيادة على الـ 4 دوال الأساسية، ومن غير ما أغير أي توقيع موجود، فمش هيكسر حاجة عنده.

---

## 6. الاختبارات (TestStack.cpp)

كتبت 22 check، كل واحد بيطبع `PASS` أو `FAIL` (مش `SKIPPED`)، وفي الآخر بيطبع العدد:

1. **Stack فاضية:** `isEmpty` بترجع true، و `peek` و `pop` بيرجعوا `nullopt` من غير crash.
2. **LIFO:** ضفت زيارتين (1 Nov ثم 20 Nov). أول `pop` رجّع 20 Nov وتاني `pop` رجّع 1 Nov. و `peek` مابيشيلش حاجة.
3. **استقلال كل مريض:** عملت `map` فيها مريضين. شلت زيارة من مريض 2، ومريض 1 فضل زي ما هو.
4. **النسخ:** نسخت Stack وغيرت في النسخة، والأصل ماتأثرش، والترتيب فضل صح.
5. **clear:** بتفضّي الـ Stack وبعدها تقدر تستخدمها تاني عادي.

### النتيجة الفعلية (من menu اختيار 9)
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
اتجرب بـ g++ C++17 مع AddressSanitizer، ومفيش memory leak ولا أخطاء ذاكرة.

> شغّلها بنفسك على اللابتوب وخد screenshot للنتيجة دي علشان التقرير (Section 8. Stack).

---

## 7. أسئلة ممكن تتسأل فيها في المناقشة

- **ليه Stack ومش Queue للتاريخ الطبي؟** لأن الدكتور عايز يشوف آخر زيارة الأول (LIFO)، الـ Queue بتطلّع الأقدم الأول (FIFO).
- **إيه التعقيد الزمني؟** push و pop و peek و isEmpty كلهم O(1). الـ clear والـ print والنسخ O(n). المساحة O(n) لعدد الزيارات.
- **إيه اللي يحصل لو عملت pop على Stack فاضية؟** بترجع `std::nullopt` من غير crash.
- **إزاي اتأكدت إن مفيش memory leak؟** كل `new` في `push` قصاده `delete` في `pop` أو `clear`، والـ Destructor بيندَه `clear`.
- **ليه مش `std::stack`؟** لأن المشروع طالب نبني الـ Data Structures بنفسنا.
- **ليه كل مريض ليه Stack لوحده؟** علشان التاريخ الطبي بتاع مريض مايتخلطش بتاع مريض تاني.

---

## 8. ملخص في جملتين (للتقرير)

The patient medical history is implemented as a custom stack built on a singly linked list, where the head node is the top, so the latest visit is always returned first (LIFO). Push, pop, peek and isEmpty run in O(1), empty operations return std::nullopt, and each patient owns an independent stack with proper deep copy and memory cleanup.
