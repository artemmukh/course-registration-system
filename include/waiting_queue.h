/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: waiting_queue.h
 * Role: Strong #1 — Manual FIFO Waiting Queue (aligned with DS_Week6_Queue)
 */

#ifndef WAITING_QUEUE_H
#define WAITING_QUEUE_H

#include <string>

struct QueueNode {
    std::string studentId;
    QueueNode* prev;
    QueueNode* next;

    explicit QueueNode(const std::string& id)
        : studentId(id), prev(nullptr), next(nullptr) {}
};

/*
 * Manually implemented linked FIFO Waiting Queue for a course.
 * - Standard FIFO operations: enqueue (rear) O(1), dequeue (front) O(1).
 * - Atomic Undo helper: enqueueFront O(1) restores a promoted student to the exact front.
 * - Cascading Delete helper: removeById O(n) removes a deleted student from anywhere in queue.
 */
class WaitingQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    WaitingQueue();
    ~WaitingQueue();

    WaitingQueue(const WaitingQueue&) = delete;
    WaitingQueue& operator=(const WaitingQueue&) = delete;

    // O(1) — FIFO enqueue at REAR.
    void enqueue(const std::string& studentId);

    // O(1) — FIFO dequeue from FRONT. Returns false on UNDERFLOW (empty queue).
    bool dequeue(std::string& outStudentId);

    // O(1) — inserts at FRONT so atomic Undo preserves exact FIFO priority.
    void enqueueFront(const std::string& studentId);

    // O(n) — removes a specific student ID (used during cascading delete or waitlist cancel).
    bool removeById(const std::string& studentId);

    // O(n) — checks whether studentId is already waiting in this queue.
    bool contains(const std::string& studentId) const;

    // O(1) — inspects front element without removing it.
    bool peekFront(std::string& outStudentId) const;

    // Copies queued student IDs in FIFO order into a caller-provided array. O(n).
    int toIdArray(std::string* outArray, int maxCount) const;

    bool isEmpty() const { return front == nullptr; }
    int size() const { return count; }
    void clear();
};

#endif // WAITING_QUEUE_H
