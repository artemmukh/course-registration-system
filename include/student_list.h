/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: student_list.h
 * Role: Strong #2 — Manual Doubly Linked List (aligned with DS_Week4_Doubly_Linked_List)
 */

#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include "student.h"
#include <string>

struct StudentNode {
    Student data;
    StudentNode* prev;
    StudentNode* next;

    explicit StudentNode(const Student& student)
        : data(student), prev(nullptr), next(nullptr) {}
};

/*
 * Manually implemented Doubly Linked List storing all students in the system.
 * Uses both head and tail pointers for O(1) insertion at the end and O(1) node unlinking.
 */
class StudentList {
private:
    StudentNode* head;
    StudentNode* tail;
    int count;

public:
    StudentList();
    ~StudentList();

    // Prevent accidental shallow copies of raw linked-list pointers.
    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;

    // O(1) — appends a new student at the tail.
    bool insertEnd(const Student& student);

    // O(n) search + O(1) unlink — deletes student with matching ID.
    bool deleteById(const std::string& id);

    // O(n) — finds node/student by ID (returns nullptr if not found).
    Student* findById(const std::string& id);
    const Student* findById(const std::string& id) const;
    bool contains(const std::string& id) const;

    // Copies pointers to all Student records into a caller-provided raw array.
    // Returns the number of pointers written. O(n).
    int toPointerArray(Student** outArray, int maxCount) const;

    StudentNode* getHead() const { return head; }
    int size() const { return count; }
    bool isEmpty() const { return head == nullptr; }

    // Frees all dynamically allocated nodes. O(n).
    void clear();
};

#endif // STUDENT_LIST_H
