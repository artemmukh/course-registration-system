# Course Lecture Alignment (`DS_Week2` – `DS_Week6.1`)

Primary-source reference compiled from INHA University in Tashkent (SOCIE) Data Structure lecture notes in `/home/artem/Documents/obsidian-notes/INHA/Sophomore/Data Structure`.

## 1. Searching & Sorting (`DS_Week2_Searching_Sorting_Recursion.md`)
- **Searching taught in class**:
  - **Linear Search**: Best $\Omega(1)$, Average $\Theta(n)$, Worst $O(n)$, Space $\Theta(1)$. Works on unsorted collections.
  - **Binary Search (iterative & recursive)**: Best $\Omega(1)$, Worst $O(\log n)$. Iterative space $\Theta(1)$ (used in `SearchSort::binarySearchById`).
- **Sorting taught in class**:
  - **Bubble Sort**: $\Theta(n^2)$ (or $O(n)$ best with `swapped` flag).
  - **Selection Sort**: Always $\Theta(n^2)$ comparisons, $\le n - 1$ swaps.
  - **Insertion Sort**: Best $\Omega(n)$, Average/Worst $\Theta(n^2)$, Space $\Theta(1)$, **stable** and **adaptive** (selected for `SearchSort::insertionSortById` and `insertionSortByName`; also appears in `DS_Week4_Doubly_Linked_List.md`).

## 2. Linked Lists (`DS_Week3_Linked_List.md`, `DS_Week4_Doubly_Linked_List.md`)
- **Doubly Linked List** (`StudentList`): maintains both `head` and `tail` pointers (`nullptr` when empty), `head->prev == nullptr`, `tail->next == nullptr`. Handles 0-node, 1-node, head, tail, and middle deletion cleanly in $O(1)$ unlink time.

## 3. Stack (`DS_Week5_Stack.md`)
- **Array-based LIFO Stack** (`UndoStack`): `topIdx = -1` when empty, `MAX_UNDO - 1` when full.
- **Key lecture rule**: Always check `Stack Overflow` / `Stack Underflow` **before** modifying `topIdx`.

## 4. Queue (`DS_Week6_Queue.md`, `DS_Week6.1_Circular_Queue_Deque.md`)
- **Linked FIFO Queue** (`WaitingQueue`): `front` for dequeue and `rear` for enqueue, resetting `rear = nullptr` when the last element is dequeued. Checks `UNDERFLOW` before mutating pointers. Extended with $O(1)$ `enqueueFront` (for atomic Undo rollback) and $O(n)$ `removeById` (for cascading student deletion).
