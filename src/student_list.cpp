/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: student_list.cpp
 * Purpose: Implementation of manual Doubly Linked List for student records.
 */

#include "student_list.h"

StudentList::StudentList() : head(nullptr), tail(nullptr), count(0) {}

StudentList::~StudentList() {
    clear();
}

bool StudentList::insertEnd(const Student& student) {
    if (contains(student.id)) {
        return false; // Duplicate student ID rejected
    }

    StudentNode* node = new StudentNode(student);
    if (head == nullptr) {
        // Empty list: both head and tail point to the single node
        head = node;
        tail = node;
    } else {
        // Non-empty list: link after tail in O(1)
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    ++count;
    return true;
}

bool StudentList::deleteById(const std::string& id) {
    StudentNode* cur = head;
    while (cur != nullptr && cur->data.id != id) {
        cur = cur->next;
    }
    if (cur == nullptr) {
        return false; // Empty list or ID not found
    }

    // Re-link previous pointer (or update head)
    if (cur->prev != nullptr) {
        cur->prev->next = cur->next;
    } else {
        head = cur->next;
    }

    // Re-link next pointer (or update tail)
    if (cur->next != nullptr) {
        cur->next->prev = cur->prev;
    } else {
        tail = cur->prev;
    }

    delete cur;
    --count;
    return true;
}

Student* StudentList::findById(const std::string& id) {
    StudentNode* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return &(cur->data);
        }
        cur = cur->next;
    }
    return nullptr;
}

const Student* StudentList::findById(const std::string& id) const {
    StudentNode* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return &(cur->data);
        }
        cur = cur->next;
    }
    return nullptr;
}

bool StudentList::contains(const std::string& id) const {
    return findById(id) != nullptr;
}

int StudentList::toPointerArray(Student** outArray, int maxCount) const {
    if (outArray == nullptr || maxCount <= 0) {
        return 0;
    }
    int written = 0;
    StudentNode* cur = head;
    while (cur != nullptr && written < maxCount) {
        outArray[written++] = &(cur->data);
        cur = cur->next;
    }
    return written;
}

void StudentList::clear() {
    StudentNode* cur = head;
    while (cur != nullptr) {
        StudentNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}
