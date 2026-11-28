# Student Course Registration & Waiting List System

**Course:** Data Structures — Mini Project Activity (Section 2)  
**Institution:** SOCIE, INHA University in Tashkent  
**Team Name:** `asxar tamaev`  

### Team Members
1. `U2510049` — Muxamedjanov Artyom
2. `U2510042` — Sirazetdinov Asxar
3. `U2510017` — Vershkov Yan
4. `U2510025` — Bazarov Akbar

---

## Build & Run

### Option 1: Single-command `g++` (simplest for eClass grading)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o course_reg_cli
./course_reg_cli
```

### Option 2: CMake + Ninja (builds CLI + Automated Tests)
```bash
cmake -B build -G Ninja
cmake --build build
./build/course_reg_tests   # Run automated unit & edge-case tests
./build/course_reg_cli     # Launch menu-driven application
```

---

## Core Data Structures (100% Manual — No STL Containers)

| Data Structure | Where Used | Implementation File | Key Operations & Complexity |
|---|---|---|---|
| **Array** | Courses (`Course courses[MAX_COURSES]`), enrolled seat lists (`enrolledIds[MAX_SEATS]`), sorting pointer buffer (`Student**`) | `include/course.h`, `src/course.cpp` | Direct index access $O(1)$, seat search/removal $O(C)$ |
| **Doubly Linked List** | All student records (`StudentList` with `head` & `tail`) | `include/student_list.h`, `src/student_list.cpp` | `insertEnd` $O(1)$, `findById` $O(n)$, `deleteById` $O(n)$ search + $O(1)$ unlink |
| **Queue (FIFO)** | Per-course waiting list (`WaitingQueue` with `front` & `rear`) | `include/waiting_queue.h`, `src/waiting_queue.cpp` | `enqueue` $O(1)$, `dequeue` $O(1)$, `enqueueFront` (atomic Undo) $O(1)$, `removeById` (cascade delete) $O(n)$ |
| **Stack (LIFO)** | Recent cancellation history (`UndoStack` array stack) | `include/undo_stack.h`, `src/undo_stack.cpp` | `push` $O(1)$ (Overflow check), `pop` $O(1)$ (Underflow check) |

---

## Searching & Sorting Algorithms (Aligned with `DS_Week2`)

| Algorithm | Purpose | Best | Average | Worst | Space |
|---|---|---|---|---|---|
| **Insertion Sort** (`insertionSortById`, `insertionSortByName`) | Sort students by Name or ID (stable & adaptive) | $\Omega(n)$ | $\Theta(n^2)$ | $O(n^2)$ | $O(1)$ |
| **Selection Sort** (`selectionSortById`, `selectionSortByName`) | Sort students by Name or ID ($\le n-1$ swaps) | $\Theta(n^2)$ | $\Theta(n^2)$ | $\Theta(n^2)$ | $O(1)$ |
| **Bubble Sort** (`bubbleSortById`, `bubbleSortByName`) | Sort students by Name or ID (early-exit `swapped` flag, stable) | $O(n)$ | $\Theta(n^2)$ | $\Theta(n^2)$ | $O(1)$ |
| **Binary Search** (`binarySearchById`, iterative) | Search student by ID on sorted array | $\Omega(1)$ | $\Theta(\log n)$ | $O(\log n)$ | $O(1)$ |
| **Linear Search** (`linearSearchByCourse`) | Find all students enrolled in a given course | $\Omega(1)$ | $\Theta(n)$ | $O(n)$ | $O(1)$ extra |

---

## 4-Member Ownership Split (1 Data Structure per Member — for Viva)

| Member Slot | Owned Data Structure | Files | Secondary Responsibility |
|---|---|---|---|
| **Member 1 (Strong #1)** | **Doubly Linked List (`StudentList`)** | `include/student_list.h`, `src/student_list.cpp`, `include/registration_system.h`, `src/registration_system.cpp` | System Facade, CMake build & architecture |
| **Member 2 (Strong #2)** | **FIFO Queue (`WaitingQueue`)** | `include/waiting_queue.h`, `src/waiting_queue.cpp` | Waitlist auto-promotion, `enqueueFront` for atomic Undo, `removeById` for cascading delete |
| **Member 3 (Weaker #1)** | **LIFO Stack (`UndoStack`)** | `include/undo_stack.h`, `src/undo_stack.cpp`, `include/search_sort.h`, `src/search_sort.cpp` | Manual Insertion / Selection / Bubble Sort + Binary & Linear Search |
| **Member 4 (Weaker #2)** | **Array (`Course` & seat arrays)** | `include/course.h`, `src/course.cpp`, `include/cli_menu.h`, `src/cli_menu.cpp`, `src/main.cpp` | CLI Menu, input validation, Demo Seed (7 courses + 8 students) |
