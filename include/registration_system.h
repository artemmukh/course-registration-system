/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: registration_system.h
 * Role: Strong #2 — Core Facade tying together Array (courses), DLL (students),
 *                   FIFO Queue (waitlists), LIFO Stack (undo), and SearchSort.
 */

#ifndef REGISTRATION_SYSTEM_H
#define REGISTRATION_SYSTEM_H

#include "course.h"
#include "search_sort.h"
#include "student.h"
#include "student_list.h"
#include "undo_stack.h"
#include <istream>
#include <ostream>
#include <string>

constexpr int MAX_COURSES = 20;

struct OperationResult {
    bool success;
    std::string message;
};

class RegistrationSystem {
private:
    Course courses[MAX_COURSES]; // Manual fixed-capacity array of courses
    int courseCount;
    StudentList students;        // Manual Doubly Linked List of students
    UndoStack undoStack;         // Manual Array-based LIFO Stack for cancellation Undo

    int findCourseIndex(const std::string& courseCode) const;

public:
    RegistrationSystem();

    // Course management
    void loadDefaultCourses();
    OperationResult addCourse(const std::string& rawCode, const std::string& rawTitle, int capacity);
    int getCourseCount() const { return courseCount; }
    const Course* getCourseAt(int index) const;
    const Course* findCourse(const std::string& rawCode) const;

    // 1. Add and delete student records (delete is cascading across courses & waitlists)
    OperationResult addStudent(const std::string& rawId, const std::string& rawName);
    OperationResult deleteStudent(const std::string& rawId);

    // 2 & 3. Register student in course (or FIFO waitlist if full) & Cancel registration
    OperationResult registerStudent(const std::string& rawStudentId, const std::string& rawCourseCode);
    OperationResult cancelRegistration(const std::string& rawStudentId, const std::string& rawCourseCode);

    // 4. Atomic Undo for the most recent enrollment cancellation using Stack
    OperationResult undoLastCancellation();

    // 5. Search students by ID (Binary Search) or by enrolled course (Linear Search)
    Student* searchStudentById(const std::string& rawId) const;
    int searchStudentsByCourse(const std::string& rawCourseCode, Student** outArr, int maxCount) const;

    // 6. Sort students by Name or ID using chosen manual algorithm (Insertion / Selection / Bubble)
    // If `onlyEnrolled` is true, includes only students enrolled in at least one course.
    int getSortedStudents(bool sortByName, bool onlyEnrolled, Student** outArr, int maxCount,
                          SearchSort::SortAlgorithm algo = SearchSort::SortAlgorithm::Insertion) const;

    // Helper queries for display & UI
    int getStudentCount() const { return students.size(); }
    int getUndoCount() const { return undoStack.size(); }
    bool isStudentEnrolledAnywhere(const std::string& studentId) const;
    int getStudentEnrolledCourses(const std::string& studentId, std::string* outCodes, int maxCount) const;
    int getStudentWaitlistedCourses(const std::string& studentId, std::string* outCodes, int maxCount) const;

    // File I/O via std::istream / std::ostream (backed by std::ifstream / std::ofstream)
    OperationResult loadStudentsFromStream(std::istream& in);
    OperationResult saveStudentsToStream(std::ostream& out) const;
    OperationResult loadStudentsFromFile(const std::string& filePath);
    OperationResult saveStudentsToFile(const std::string& filePath) const;

    // Demo Seed: resets state and loads the 7 INHA Sophomore courses + 8 sample students
    void loadDemoSeed();
    void clearAll();
};

#endif // REGISTRATION_SYSTEM_H
