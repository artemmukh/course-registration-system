/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: undo_stack.h
 * Role: Strong #2 — Manual Array-Based LIFO Stack (aligned with DS_Week5_Stack)
 */

#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include <string>

constexpr int MAX_UNDO = 100;

/*
 * Captures an atomic cancellation event so Undo can:
 *  1) Restore `studentId` back into `courseCode`
 *  2) If `hadPromotion` is true, move `promotedStudentId` back to the FRONT of the waitlist
 */
struct UndoRecord {
    std::string studentId;
    std::string courseCode;
    std::string promotedStudentId;
    bool hadPromotion;

    UndoRecord()
        : studentId(""), courseCode(""), promotedStudentId(""), hadPromotion(false) {}

    UndoRecord(const std::string& sId, const std::string& cCode,
               const std::string& pId, bool promoted)
        : studentId(sId), courseCode(cCode),
          promotedStudentId(pId), hadPromotion(promoted) {}
};

/*
 * Manually implemented Array-based Stack (LIFO).
 * Checks Stack Overflow / Stack Underflow BEFORE modifying topIdx.
 */
class UndoStack {
private:
    UndoRecord data[MAX_UNDO];
    int topIdx; // -1 when empty, MAX_UNDO - 1 when full

public:
    UndoStack();

    // O(1) — returns false on Stack Overflow (topIdx >= MAX_UNDO - 1).
    bool push(const UndoRecord& record);

    // O(1) — returns false on Stack Underflow (topIdx < 0).
    bool pop(UndoRecord& outRecord);

    // O(1) — inspects top record without popping.
    bool peek(UndoRecord& outRecord) const;

    bool isEmpty() const { return topIdx < 0; }
    bool isFull() const { return topIdx >= MAX_UNDO - 1; }
    int size() const { return topIdx + 1; }
    void clear() { topIdx = -1; }
};

#endif // UNDO_STACK_H
