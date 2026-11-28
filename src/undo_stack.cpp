/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: undo_stack.cpp
 * Purpose: Implementation of manual Array-based Undo Stack.
 */

#include "undo_stack.h"

UndoStack::UndoStack() : topIdx(-1) {}

bool UndoStack::push(const UndoRecord& record) {
    // Explicit Stack Overflow check BEFORE modifying topIdx
    if (isFull()) {
        return false;
    }
    data[++topIdx] = record;
    return true;
}

bool UndoStack::pop(UndoRecord& outRecord) {
    // Explicit Stack Underflow check BEFORE modifying topIdx
    if (isEmpty()) {
        return false;
    }
    outRecord = data[topIdx--];
    return true;
}

bool UndoStack::peek(UndoRecord& outRecord) const {
    if (isEmpty()) {
        return false;
    }
    outRecord = data[topIdx];
    return true;
}
