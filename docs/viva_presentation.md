# Viva Presentation Script & Workflow — Team `asxar tamaev`

**Project:** Student Course Registration and Waiting List System  
**Course:** Data Structures — Mini Project Activity (Section 2, SOCIE, INHA University in Tashkent)  
**Team Members:**
- `U2510049` — Muxamedjanov Artyom
- `U2510042` — Sirazetdinov Asxar
- `U2510017` — Vershkov Yan
- `U2510025` — Bazarov Akbar

> **Как использовать этот файл:**  
> Реплики в цитатах (`> "..."`) — готовый текст на **английском** для выступления перед Prof. Kirti Seth.  
> Инструкции вне цитат — на **русском** (что нажимать в терминале, какие файлы открыть, какие вопросы ждать).

---

## 1. Общий воркфлоу презентации и лайв-демо (~6 минут)

### Подготовка (до начала защиты)
1. Открыть терминал в папке `/home/artem/Documents/C++_projects/course-registration-system`.
2. Убедиться, что проект собран:
   ```bash
   cmake --build build
   ```
3. Запустить программу:
   ```bash
   ./build/course_reg_cli
   ```
4. Открыть в IDE/редакторе 4 вкладки с ключевыми файлами (по одному на участника):
   - `src/student_list.cpp` (Part 1)
   - `src/waiting_queue.cpp` (Part 2)
   - `src/undo_stack.cpp` + `src/search_sort.cpp` (Part 3)
   - `src/course.cpp` + `src/cli_menu.cpp` (Part 4)

### Сценарий выступления (последовательность)

```
[Part 1 — 1.5 мин] Вступление + Архитектура + Doubly Linked List
   └─ Демо в CLI: опция 11 (Load Demo Data) → опция 1 (Add Student)
         │
         ▼
[Part 2 — 1.5 мин] FIFO Waiting Queue + Registration / Cancel / Cascade Delete
   └─ Демо в CLI: опция 5 (Register в полный курс DS) → опция 6 (Cancel + авто-продвижение)
         │
         ▼
[Part 3 — 1.5 мин] LIFO Undo Stack + Atomic Undo + Search & 3 Sorts
   └─ Демо в CLI: опция 7 (Atomic Undo) → опция 7 (Stack Underflow) → 8 (Binary) → 9 (Linear) → 10 (Sorts)
         │
         ▼
[Part 4 — 1.5 мин] Arrays + Input Validation + Edge Cases + 153 Automated Tests
   └─ Демо в CLI: опция 3 (Courses) → тест кривого ввода → опция 2 (Cascade Delete) → ./build/course_reg_tests
```

---

## 2. Парты участников (4 спикера = 4 структуры данных)

---

### PART 1 — Strong #1: Вступление, Архитектура и Doubly Linked List (`StudentList`)

**Файлы для показа:** `include/student_list.h`, `src/student_list.cpp`, `include/registration_system.h`  
**Что нажимать в терминале:** `11` (Load Demo Data) → `1` (добавить `u2510999` / `Test Student`, чтобы показать нормализацию `u` → `U`).

#### Текст выступления (English):
> "Good afternoon, Professor. We are team **asxar tamaev** from **Section 2**: Muxamedjanov Artyom, Sirazetdinov Asxar, Vershkov Yan, and Bazarov Akbar.
>
> Our project is the **Student Course Registration and Waiting List System**, implemented in **C++17** with a clean separation between the core logic and the menu-driven console interface. Following the guidelines, we implemented all four core data structures — **Array, Doubly Linked List, FIFO Queue, and LIFO Stack** — as well as all searching and sorting algorithms **manually**, without using STL containers like `std::vector`, `std::list`, `std::queue`, or `std::stack`.
>
> I am responsible for the overall system architecture and the **Doubly Linked List** (`StudentList`), which stores all student records in memory. Each `StudentNode` holds a `Student` struct (ID and full name) along with `prev` and `next` pointers. By maintaining both `head` and `tail` pointers:
> - Inserting a new student at the end (`insertEnd`) takes **$O(1)$** time.
> - Searching by ID (`findById`) takes **$O(n)$** time.
> - Deleting a student (`deleteById`) takes **$O(n)$** to locate the node and **$O(1)$** to unlink it by updating `prev` and `next` pointers — safely handling empty lists, single-node lists, head, tail, and middle nodes.
> - Our destructor calls `clear()` to free all dynamically allocated nodes, preventing memory leaks.
>
> Let me load our built-in demo dataset — our 7 real INHA Sophomore courses and 8 students — and add a new student record to demonstrate ID validation and insertion."

*(Нажать `11`, показать таблицу курсов, затем нажать `1`, ввести `u2510999` и `Test Student`. Передать слово Part 2:)*

> "Now my teammate will explain the **FIFO Waiting Queue** and course enrollment logic."

#### Возможные вопросы профессора к Part 1:
- **Why Doubly Linked List instead of Singly Linked List?**  
  *"Because with `prev` and `tail` pointers, we get $O(1)$ insertion at the end and clean $O(1)$ unlinking of a located node without needing to track a separate `prev` pointer during deletion."*
- **What happens if you delete from an empty list?**  
  *"`head == nullptr` is checked immediately; `deleteById` returns `false` safely without dereferencing a null pointer."*

---

### PART 2 — Strong #2: FIFO Waiting Queue (`WaitingQueue`) и логика зачисления

**Файлы для показа:** `include/waiting_queue.h`, `src/waiting_queue.cpp`, `src/registration_system.cpp`  
**Что нажимать в терминале:** `5` (записать `U2510999` в заполненный курс `DS` → попадает в конец FIFO-очереди #3) → `6` (отменить `U2510049` в `DS` → показать авто-продвижение `U2510017` из начала очереди).

#### Текст выступления (English):
> "Thank you. I implemented the **FIFO Waiting Queue** (`WaitingQueue`) and the enrollment/cancellation workflow.
>
> Every course has a fixed seat limit (`capacity`). When a student registers for a course:
> - First, we validate that the student and course exist and reject duplicate enrollments or duplicate waitlist entries.
> - If a seat is available, the student is enrolled directly.
> - If the course is **full**, the student is added to that course's **FIFO Waiting Queue** via `enqueue()` at the `rear` pointer in **$O(1)$** time.
>
> When an enrolled student cancels their registration, we automatically call `dequeue()` from the `front` pointer in **$O(1)$** time — strictly preserving First-In-First-Out fairness — and promote that student into the freed seat. Before modifying pointers, `dequeue()` always checks for **Queue Underflow** (`front == nullptr`) and resets `rear = nullptr` when the last element is removed.
>
> We also added two helper operations on our linked queue to handle real-world edge cases cleanly:
> - `enqueueFront()` in **$O(1)$** — used by our atomic Undo feature to put an auto-promoted student back at the very front of the queue without losing their priority.
> - `removeById()` in **$O(n)$** — used during cascading student deletion so a deleted student is cleanly removed from any waiting list.
>
> Let me demonstrate this live: our `DS` course has capacity 2 and is currently full, with `U2510017` at position #1 and `U2510025` at position #2. First I register `U2510999` into `DS` — they go to waitlist position #3. Next I cancel `U2510049` from `DS` — notice that `U2510017` is immediately auto-promoted."

*(Нажать `5` → `U2510999` → `DS`. Затем нажать `6` → `U2510049` → `DS`. Передать слово Part 3:)*

> "Now my teammate will demonstrate how our **LIFO Stack** undoes this cancellation atomically, along with our searching and sorting algorithms."

#### Возможные вопросы профессора к Part 2:
- **Why linked-list queue instead of a fixed linear array queue?**  
  *"A linear array queue suffers from false overflow and fixed capacity, whereas a linked queue has dynamic size, $O(1)$ `enqueue`/`dequeue`, and lets us support $O(1)$ `enqueueFront` for atomic Undo and $O(n)$ `removeById` for cascading deletion."*
- **What is the time complexity of `enqueue` and `dequeue`?**  
  *"Both are $O(1)$ because we maintain both `front` and `rear` pointers."*

---

### PART 3 — Weaker #1: LIFO Undo Stack (`UndoStack`) + Searching & Sorting (`SearchSort`)

**Файлы для показа:** `include/undo_stack.h`, `src/undo_stack.cpp`, `include/search_sort.h`, `src/search_sort.cpp`  
**Что нажимать в терминале:** `7` (Atomic Undo — `U2510049` возвращается в `DS`, `U2510017` возвращается в **начало** очереди) → ещё раз `7` (показать `Stack UNDERFLOW`) → `8` (Binary Search: `U2510025`) → `9` (Linear Search: `DS`) → `10` (Sort by Name, All students, Insertion/Selection/Bubble Sort).

#### Текст выступления (English):
> "Thank you. I am responsible for two parts: the **LIFO Undo Stack** (`UndoStack`) and the **Searching and Sorting** module (`SearchSort`).
>
> First, our `UndoStack` is a manually implemented **array-based stack** (`MAX_UNDO = 100`, initialized with `topIdx = -1`). Following our lecture conventions, `push()` checks for **Stack Overflow** (`topIdx >= MAX_UNDO - 1`) and `pop()` checks for **Stack Underflow** (`topIdx < 0`) **before** modifying `topIdx`. Both operations run in **$O(1)$** time.
>
> Each `UndoRecord` stores the cancelled `studentId`, `courseCode`, and whether another student was auto-promoted (`promotedStudentId`). When we run **Undo**, the system pops the top record, moves the promoted student back to the **front** of the waiting queue, and restores the original student to the course. Let me demonstrate Undo right now — and then press Undo a second time to show our **Stack Underflow** protection."

*(Нажать `7`, показать сообщение об откате, нажать `7` ещё раз → показать `Stack UNDERFLOW`.)*

> "Second, for searching and sorting — all implemented manually without `std::sort` or `std::binary_search`:
> - **Binary Search by Student ID** (`binarySearchById`): works on a pointer array sorted by ID in **$O(\log n)$** time and **$O(1)$** space.
> - **Linear Search by Course** (`linearSearchByCourse`): scans the student list in **$O(n)$** time to find all students enrolled in a given course.
> - **Three manual sorting algorithms** (by Name or by ID, all $O(1)$ in-place space):
>   1. **Insertion Sort** — stable and adaptive: $\Omega(n)$ best case, $\Theta(n^2)$ average/worst.
>   2. **Selection Sort** — always $\Theta(n^2)$ comparisons, at most $n - 1$ swaps.
>   3. **Bubble Sort** with an early-exit `swapped` flag — stable, $O(n)$ best case, $\Theta(n^2)$ worst case.
>
> Let me demonstrate Binary Search for `U2510025`, Linear Search for `DS`, and sorting all students by Name."

*(Нажать `8` → `U2510025`; нажать `9` → `DS`; нажать `10` → `1` → `1` → `1`. Передать слово Part 4:)*

> "Finally, my teammate will explain our **Array** structures, input validation, edge-case handling, and automated tests."

#### Возможные вопросы профессора к Part 3:
- **Why do we sort before Binary Search?**  
  *"Binary Search requires the array to be sorted so we can eliminate half the search space at each step, achieving $O(\log n)$ time."*
- **Which of your 3 sorting algorithms is best for nearly sorted data and why?**  
  *"Insertion Sort (and optimized Bubble Sort) — both run in $O(n)$ time on nearly sorted data, and Insertion Sort is stable with fewer swaps than Bubble Sort."*
- **What happens if a student cancels, then gets deleted, and then someone presses Undo?**  
  *"`undoLastCancellation()` checks whether the student still exists in `StudentList` before restoring them, so it fails safely without corrupting the course array."*

---

### PART 4 — Weaker #2: Arrays (`Course`), Input Validation, Edge Cases & Tests

**Файлы для показа:** `include/course.h`, `src/course.cpp`, `src/cli_menu.cpp`, `tests/test_system.cpp`  
**Что нажимать в терминале:** `3` (показать таблицу 7 курсов и очереди) → ввести `abc` в меню (показать валидацию) → `2` (удалить `U2510999` — каскадная очистка) → `0` (выйти) → запустить `./build/course_reg_tests` (показать `Tests passed: 153 / Tests failed: 0`).

#### Текст выступления (English):
> "Thank you. I worked on the **Array** structures (`Course` and seat arrays), the **menu-driven CLI**, input validation, and edge-case testing.
>
> We use manual arrays in three meaningful places:
> 1. `Course courses[MAX_COURSES]` in `RegistrationSystem` — stores our 7 preloaded INHA Sophomore courses (`AE3`, `APJ`, `BK1`, `CL`, `DS`, `EM`, `LA`) and allows adding new courses up to `MAX_COURSES = 20`.
> 2. `std::string enrolledIds[MAX_SEATS]` inside each `Course` — tracks currently enrolled students up to the course's `capacity`. When a student is removed (`removeEnrolled`), we shift subsequent elements left in **$O(C)$** time to keep the array contiguous with no gaps.
> 3. A temporary raw pointer array `Student**` for running our manual sorting and Binary Search algorithms.
>
> For **input validation**, all console inputs use safe `std::getline` parsing so entering letters instead of numbers never breaks `std::cin`. Student IDs are strictly validated to match the INHA format (`U` + 7 digits) and normalized to uppercase.
>
> Let me show the course overview table, test invalid input handling, perform a cascading student deletion, and finally run our **automated test suite**."

*(Нажать `3`, затем ввести `abc` в меню, затем нажать `2` → `U2510999`, затем `0` для выхода и выполнить `./build/course_reg_tests`.)*

> "As you can see, all **153 automated unit and edge-case tests pass** — verifying empty/full structures, Stack Overflow/Underflow, Queue Underflow, FIFO promotion, atomic Undo, cascading deletion, and all search and sort algorithms. Thank you for your attention — we are ready for your questions!"

#### Возможные вопросы профессора к Part 4:
- **Why do you shift elements left in `removeEnrolled()`?**  
  *"To keep `enrolledIds[0 .. enrolledCount-1]` contiguous without empty holes, which keeps traversal and display simple and predictable."*
- **What edge cases did you test?**  
  *"Invalid ID formats, duplicate student IDs, duplicate registrations, deleting from an empty list, Stack Overflow at `MAX_UNDO = 100`, Stack Underflow on empty Undo, Undo after student deletion, and cascading delete triggering FIFO waitlist promotion."*

---

## 3. Быстрая шпаргалка Big-O (выучить всем 4 участникам!)

| Операция | Структура / Алгоритм | Time Complexity | Space |
|---|---|---|---|
| Add Student | Doubly Linked List (`insertEnd` + duplicate check) | $O(n)$ *(вставка $O(1)$)* | $O(1)$ |
| Delete Student | DLL + Cascade across $M$ courses | $O(n + M \cdot (C + W))$ | $O(1)$ |
| Enqueue / Dequeue Waitlist | Linked FIFO Queue (`front`/`rear`) | **$O(1)$** | $O(1)$ |
| Push / Pop Undo | Array-based LIFO Stack (`topIdx`) | **$O(1)$** | $O(1)$ |
| Search by ID | Iterative Binary Search (on sorted array) | **$O(\log n)$** | $O(1)$ |
| Search by Course | Linear Search over students | **$O(n)$** | $O(1)$ extra |
| Sort by Name / ID | Insertion / Selection / Bubble Sort | $\Omega(n)$..$O(n^2)$ | $O(1)$ |
