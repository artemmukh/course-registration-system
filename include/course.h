/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: course.h
 * Role: Strong #1 — Course entity using a fixed-capacity array of enrolled IDs + WaitingQueue.
 */

#ifndef COURSE_H
#define COURSE_H

#include "waiting_queue.h"
#include <string>

constexpr int MAX_SEATS = 100;

struct Course {
    std::string code;                   // Short code, e.g. "DS", "APJ", "AE3"
    std::string title;                  // Full course title, e.g. "Data Structure"
    int capacity;                       // Seat limit (1 .. MAX_SEATS)
    std::string enrolledIds[MAX_SEATS]; // Manual fixed-capacity array of enrolled student IDs
    int enrolledCount;                  // Current number of enrolled students
    WaitingQueue waitlist;              // Manual FIFO waiting queue for overflow students

    Course();

    void init(const std::string& courseCode, const std::string& courseTitle, int seatLimit);
    void resetEnrollments();

    bool isFull() const { return enrolledCount >= capacity; }
    bool isEnrolled(const std::string& studentId) const;
    bool isWaitlisted(const std::string& studentId) const { return waitlist.contains(studentId); }

    // Adds studentId to enrolledIds[] if capacity permits and not already enrolled. O(n).
    bool addEnrolled(const std::string& studentId);

    // Removes studentId from enrolledIds[] preserving order via left-shift. O(n).
    bool removeEnrolled(const std::string& studentId);
};

#endif // COURSE_H
