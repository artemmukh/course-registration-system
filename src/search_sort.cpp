/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: search_sort.cpp
 * Purpose: Manual implementations of Insertion Sort, Binary Search, and Linear Search.
 */

#include "search_sort.h"

namespace SearchSort {

void insertionSortById(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 1; i < n; ++i) {
        Student* key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->id > key->id) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

static bool nameComesAfter(const Student* a, const Student* b) {
    std::string aLower = toLowerString(a->name);
    std::string bLower = toLowerString(b->name);
    if (aLower != bLower) {
        return aLower > bLower;
    }
    // Stable deterministic tie-breaker by ID
    return a->id > b->id;
}

static void swapPtr(Student*& a, Student*& b) {
    Student* tmp = a;
    a = b;
    b = tmp;
}

void insertionSortByName(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 1; i < n; ++i) {
        Student* key = arr[i];
        int j = i - 1;
        while (j >= 0 && nameComesAfter(arr[j], key)) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void selectionSortById(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j]->id < arr[minIdx]->id) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapPtr(arr[i], arr[minIdx]);
        }
    }
}

void selectionSortByName(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (nameComesAfter(arr[minIdx], arr[j])) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapPtr(arr[i], arr[minIdx]);
        }
    }
}

void bubbleSortById(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (arr[j]->id > arr[j + 1]->id) {
                swapPtr(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break; // Already sorted -> O(n) best case
        }
    }
}

void bubbleSortByName(Student** arr, int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (nameComesAfter(arr[j], arr[j + 1])) {
                swapPtr(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break; // Already sorted -> O(n) best case
        }
    }
}

void sortStudents(Student** arr, int n, bool sortByName, SortAlgorithm algo) {
    switch (algo) {
        case SortAlgorithm::Selection:
            if (sortByName) selectionSortByName(arr, n);
            else selectionSortById(arr, n);
            break;
        case SortAlgorithm::Bubble:
            if (sortByName) bubbleSortByName(arr, n);
            else bubbleSortById(arr, n);
            break;
        case SortAlgorithm::Insertion:
        default:
            if (sortByName) insertionSortByName(arr, n);
            else insertionSortById(arr, n);
            break;
    }
}

Student* binarySearchById(Student** sortedArr, int n, const std::string& targetId) {
    if (sortedArr == nullptr || n <= 0) {
        return nullptr;
    }
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sortedArr[mid]->id == targetId) {
            return sortedArr[mid];
        } else if (sortedArr[mid]->id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr;
}

int linearSearchByCourse(const Course& course, const StudentList& students,
                         Student** outArr, int maxCount) {
    if (outArr == nullptr || maxCount <= 0) {
        return 0;
    }
    int found = 0;
    StudentNode* cur = students.getHead();
    while (cur != nullptr && found < maxCount) {
        if (course.isEnrolled(cur->data.id)) {
            outArr[found++] = &(cur->data);
        }
        cur = cur->next;
    }
    return found;
}

} // namespace SearchSort
