/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: course.cpp
 * Purpose: Implementation of Course seat array management.
 */

#include "course.h"

Course::Course() : code(""), title(""), capacity(0), enrolledCount(0) {}

void Course::init(const std::string& courseCode, const std::string& courseTitle, int seatLimit) {
    code = courseCode;
    title = courseTitle;
    if (seatLimit < 1) {
        capacity = 1;
    } else if (seatLimit > MAX_SEATS) {
        capacity = MAX_SEATS;
    } else {
        capacity = seatLimit;
    }
    enrolledCount = 0;
    waitlist.clear();
}

void Course::resetEnrollments() {
    enrolledCount = 0;
    waitlist.clear();
}

bool Course::isEnrolled(const std::string& studentId) const {
    for (int i = 0; i < enrolledCount; ++i) {
        if (enrolledIds[i] == studentId) {
            return true;
        }
    }
    return false;
}

bool Course::addEnrolled(const std::string& studentId) {
    if (isFull() || enrolledCount >= MAX_SEATS || isEnrolled(studentId)) {
        return false;
    }
    enrolledIds[enrolledCount++] = studentId;
    return true;
}

bool Course::removeEnrolled(const std::string& studentId) {
    int idx = -1;
    for (int i = 0; i < enrolledCount; ++i) {
        if (enrolledIds[i] == studentId) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        return false;
    }

    // Shift subsequent elements left to keep array contiguous
    for (int i = idx; i < enrolledCount - 1; ++i) {
        enrolledIds[i] = enrolledIds[i + 1];
    }
    enrolledIds[enrolledCount - 1].clear();
    --enrolledCount;
    return true;
}
