/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: waiting_queue.cpp
 * Purpose: Implementation of manual FIFO Waiting Queue.
 */

#include "waiting_queue.h"

WaitingQueue::WaitingQueue() : front(nullptr), rear(nullptr), count(0) {}

WaitingQueue::~WaitingQueue() {
    clear();
}

void WaitingQueue::enqueue(const std::string& studentId) {
    QueueNode* node = new QueueNode(studentId);
    if (rear == nullptr) {
        // Queue was empty
        front = node;
        rear = node;
    } else {
        rear->next = node;
        node->prev = rear;
        rear = node;
    }
    ++count;
}

bool WaitingQueue::dequeue(std::string& outStudentId) {
    // Explicit UNDERFLOW check before modifying pointers
    if (front == nullptr) {
        return false;
    }

    QueueNode* temp = front;
    outStudentId = temp->studentId;

    front = front->next;
    if (front == nullptr) {
        // Queue became empty: reset rear as well
        rear = nullptr;
    } else {
        front->prev = nullptr;
    }

    delete temp;
    --count;
    return true;
}

void WaitingQueue::enqueueFront(const std::string& studentId) {
    QueueNode* node = new QueueNode(studentId);
    if (front == nullptr) {
        front = node;
        rear = node;
    } else {
        node->next = front;
        front->prev = node;
        front = node;
    }
    ++count;
}

bool WaitingQueue::removeById(const std::string& studentId) {
    QueueNode* cur = front;
    while (cur != nullptr && cur->studentId != studentId) {
        cur = cur->next;
    }
    if (cur == nullptr) {
        return false;
    }

    if (cur->prev != nullptr) {
        cur->prev->next = cur->next;
    } else {
        front = cur->next;
    }

    if (cur->next != nullptr) {
        cur->next->prev = cur->prev;
    } else {
        rear = cur->prev;
    }

    delete cur;
    --count;
    return true;
}

bool WaitingQueue::contains(const std::string& studentId) const {
    QueueNode* cur = front;
    while (cur != nullptr) {
        if (cur->studentId == studentId) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

bool WaitingQueue::peekFront(std::string& outStudentId) const {
    if (front == nullptr) {
        return false;
    }
    outStudentId = front->studentId;
    return true;
}

int WaitingQueue::toIdArray(std::string* outArray, int maxCount) const {
    if (outArray == nullptr || maxCount <= 0) {
        return 0;
    }
    int written = 0;
    QueueNode* cur = front;
    while (cur != nullptr && written < maxCount) {
        outArray[written++] = cur->studentId;
        cur = cur->next;
    }
    return written;
}

void WaitingQueue::clear() {
    QueueNode* cur = front;
    while (cur != nullptr) {
        QueueNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    front = nullptr;
    rear = nullptr;
    count = 0;
}
