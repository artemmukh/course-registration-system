/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: search_sort.h
 * Role: Weaker #1 — Manual Searching & Sorting Algorithms (from DS_Week2)
 *   - Insertion Sort (by ID and by Name): O(n) best, O(n^2) avg/worst, O(1) space, stable
 *   - Binary Search (iterative, by ID)  : O(log n) time, O(1) space
 *   - Linear Search (by enrolled course): O(n) time, O(1) extra space
 */

#ifndef SEARCH_SORT_H
#define SEARCH_SORT_H

#include "course.h"
#include "student.h"
#include "student_list.h"
#include <string>

namespace SearchSort {

enum class SortAlgorithm {
    Insertion = 1,
    Selection = 2,
    Bubble    = 3
};

// Manual in-place Insertion Sort (stable, adaptive: Best O(n), Avg/Worst O(n^2), Space O(1))
void insertionSortById(Student** arr, int n);
void insertionSortByName(Student** arr, int n);

// Manual in-place Selection Sort (Best/Avg/Worst O(n^2), <= n-1 swaps, Space O(1))
void selectionSortById(Student** arr, int n);
void selectionSortByName(Student** arr, int n);

// Manual in-place Bubble Sort with early-exit swapped flag (Best O(n), Avg/Worst O(n^2), stable, Space O(1))
void bubbleSortById(Student** arr, int n);
void bubbleSortByName(Student** arr, int n);

// Dispatcher helper for sorting by Name or ID with the chosen algorithm.
void sortStudents(Student** arr, int n, bool sortByName, SortAlgorithm algo);

// Manual iterative Binary Search on an array already sorted by Student ID.
// Returns pointer to matching Student or nullptr if not found.
Student* binarySearchById(Student** sortedArr, int n, const std::string& targetId);

// Manual Linear Search: finds all students currently enrolled in `course`.
// Writes matching Student* pointers into `outArr` (up to `maxCount`) and returns count.
int linearSearchByCourse(const Course& course, const StudentList& students,
                         Student** outArr, int maxCount);

} // namespace SearchSort

#endif // SEARCH_SORT_H
