/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: registration_system.cpp
 * Purpose: Core business logic for course registration, FIFO waitlist promotion,
 *          cascading student deletion, atomic stack-based Undo, and search/sort.
 */

#include "registration_system.h"
#include <fstream>

RegistrationSystem::RegistrationSystem() : courseCount(0) {
    loadDefaultCourses();
}

int RegistrationSystem::findCourseIndex(const std::string& courseCode) const {
    std::string normCode = toUpperString(trimString(courseCode));
    for (int i = 0; i < courseCount; ++i) {
        if (courses[i].code == normCode) {
            return i;
        }
    }
    return -1;
}

void RegistrationSystem::loadDefaultCourses() {
    courseCount = 0;
    // 7 INHA University in Tashkent (SOCIE) Sophomore courses
    addCourse("AE3", "Academic English 3", 3);
    addCourse("APJ", "Application Programming in Java", 3);
    addCourse("BK1", "Basic Korean 1", 3);
    addCourse("CL",  "Circuit and Lab", 3);
    addCourse("DS",  "Data Structure", 2); // Capacity 2 makes waitlist/Undo easy to demo
    addCourse("EM",  "Engineering Mathematics", 3);
    addCourse("LA",  "Linear Algebra", 3);
}

OperationResult RegistrationSystem::addCourse(const std::string& rawCode,
                                              const std::string& rawTitle,
                                              int capacity) {
    std::string code = toUpperString(trimString(rawCode));
    std::string title = trimString(rawTitle);

    if (code.empty() || title.empty()) {
        return {false, "Course code and title cannot be empty."};
    }
    if (capacity < 1 || capacity > MAX_SEATS) {
        return {false, "Seat capacity must be between 1 and " + std::to_string(MAX_SEATS) + "."};
    }
    if (courseCount >= MAX_COURSES) {
        return {false, "Course array is FULL (max " + std::to_string(MAX_COURSES) + " courses)."};
    }
    if (findCourseIndex(code) != -1) {
        return {false, "Course '" + code + "' already exists."};
    }

    courses[courseCount].init(code, title, capacity);
    ++courseCount;
    return {true, "Course '" + code + " - " + title + "' added (capacity: " + std::to_string(capacity) + ")."};
}

const Course* RegistrationSystem::getCourseAt(int index) const {
    if (index < 0 || index >= courseCount) {
        return nullptr;
    }
    return &courses[index];
}

const Course* RegistrationSystem::findCourse(const std::string& rawCode) const {
    int idx = findCourseIndex(rawCode);
    if (idx == -1) {
        return nullptr;
    }
    return &courses[idx];
}

OperationResult RegistrationSystem::addStudent(const std::string& rawId,
                                               const std::string& rawName) {
    std::string normId;
    if (!normalizeStudentId(rawId, normId)) {
        return {false, "Invalid Student ID format. Expected 'U' + 7 digits (e.g., U2510049)."};
    }

    std::string name = trimString(rawName);
    if (name.empty()) {
        return {false, "Student name cannot be empty."};
    }

    if (students.contains(normId)) {
        return {false, "Student '" + normId + "' already exists."};
    }

    students.insertEnd(Student{normId, name});
    return {true, "Student added: " + normId + " - " + name};
}

OperationResult RegistrationSystem::deleteStudent(const std::string& rawId) {
    if (students.isEmpty()) {
        return {false, "Student list is empty."};
    }

    std::string normId;
    if (!normalizeStudentId(rawId, normId)) {
        return {false, "Invalid Student ID format. Expected 'U' + 7 digits (e.g., U2510049)."};
    }

    if (!students.deleteById(normId)) {
        return {false, "Student '" + normId + "' not found."};
    }

    // Cascade removal across all courses and their waiting queues
    int removedCourses = 0;
    int removedWaitlists = 0;
    std::string promoDetails;

    for (int i = 0; i < courseCount; ++i) {
        if (courses[i].waitlist.removeById(normId)) {
            ++removedWaitlists;
        }
        if (courses[i].removeEnrolled(normId)) {
            ++removedCourses;
            std::string promotedId;
            if (courses[i].waitlist.dequeue(promotedId)) {
                courses[i].addEnrolled(promotedId);
                if (!promoDetails.empty()) {
                    promoDetails += ", ";
                }
                promoDetails += promotedId + " -> " + courses[i].code;
            }
        }
    }

    std::string msg = "Deleted student " + normId + " (removed from " +
                      std::to_string(removedCourses) + " course(s) and " +
                      std::to_string(removedWaitlists) + " waiting list(s)).";
    if (!promoDetails.empty()) {
        msg += " Auto-promoted from waitlist: " + promoDetails + ".";
    }
    return {true, msg};
}

OperationResult RegistrationSystem::registerStudent(const std::string& rawStudentId,
                                                    const std::string& rawCourseCode) {
    std::string normId;
    if (!normalizeStudentId(rawStudentId, normId)) {
        return {false, "Invalid Student ID format. Expected 'U' + 7 digits (e.g., U2510049)."};
    }
    if (!students.contains(normId)) {
        return {false, "Student '" + normId + "' does not exist. Add the student first."};
    }

    int cIdx = findCourseIndex(rawCourseCode);
    if (cIdx == -1) {
        return {false, "Course '" + toUpperString(trimString(rawCourseCode)) + "' not found."};
    }

    Course& course = courses[cIdx];
    if (course.isEnrolled(normId)) {
        return {false, "Student " + normId + " is already enrolled in " + course.code + "."};
    }
    if (course.isWaitlisted(normId)) {
        return {false, "Student " + normId + " is already on the waiting list for " + course.code + "."};
    }

    if (!course.isFull()) {
        course.addEnrolled(normId);
        return {true, "Enrolled " + normId + " in " + course.code + " (" +
                          std::to_string(course.enrolledCount) + "/" +
                          std::to_string(course.capacity) + " seats)."};
    }

    // Course is full -> add to FIFO waiting queue
    course.waitlist.enqueue(normId);
    return {true, "Course " + course.code + " is FULL. Added " + normId +
                      " to FIFO waiting queue (position #" +
                      std::to_string(course.waitlist.size()) + ")."};
}

OperationResult RegistrationSystem::cancelRegistration(const std::string& rawStudentId,
                                                       const std::string& rawCourseCode) {
    std::string normId;
    if (!normalizeStudentId(rawStudentId, normId)) {
        return {false, "Invalid Student ID format. Expected 'U' + 7 digits (e.g., U2510049)."};
    }
    if (!students.contains(normId)) {
        return {false, "Student '" + normId + "' not found."};
    }

    int cIdx = findCourseIndex(rawCourseCode);
    if (cIdx == -1) {
        return {false, "Course '" + toUpperString(trimString(rawCourseCode)) + "' not found."};
    }

    Course& course = courses[cIdx];

    // Case 1: Enrolled student cancels -> auto-promote from FIFO waitlist + push UndoRecord
    if (course.isEnrolled(normId)) {
        course.removeEnrolled(normId);

        std::string promotedId;
        bool hadPromotion = false;
        if (course.waitlist.dequeue(promotedId)) {
            course.addEnrolled(promotedId);
            hadPromotion = true;
        }

        UndoRecord rec(normId, course.code, promotedId, hadPromotion);
        bool pushed = undoStack.push(rec);

        std::string msg = "Cancelled enrollment of " + normId + " from " + course.code + ".";
        if (hadPromotion) {
            msg += " Auto-promoted " + promotedId + " from FIFO waiting queue.";
        }
        if (!pushed) {
            msg += " [Warning: Undo Stack OVERFLOW - cancellation not saved for Undo.]";
        }
        return {true, msg};
    }

    // Case 2: Waitlisted student cancels -> remove from queue directly
    if (course.waitlist.removeById(normId)) {
        return {true, "Removed " + normId + " from the waiting queue of " + course.code + "."};
    }

    return {false, "Student " + normId + " is neither enrolled nor waitlisted in " + course.code + "."};
}

OperationResult RegistrationSystem::undoLastCancellation() {
    UndoRecord rec;
    if (!undoStack.pop(rec)) {
        return {false, "Stack UNDERFLOW: No recent cancellation to undo."};
    }

    if (!students.contains(rec.studentId)) {
        return {false, "Cannot undo: student " + rec.studentId + " was deleted from the system."};
    }

    int cIdx = findCourseIndex(rec.courseCode);
    if (cIdx == -1) {
        return {false, "Cannot undo: course " + rec.courseCode + " no longer exists."};
    }

    Course& course = courses[cIdx];
    if (course.isEnrolled(rec.studentId)) {
        return {false, "Student " + rec.studentId + " is already enrolled in " + course.code + "."};
    }

    // Atomic rollback: if someone was auto-promoted, return them to the FRONT of the waitlist
    std::string rollbackDetail;
    if (rec.hadPromotion && course.isEnrolled(rec.promotedStudentId)) {
        course.removeEnrolled(rec.promotedStudentId);
        if (students.contains(rec.promotedStudentId)) {
            course.waitlist.enqueueFront(rec.promotedStudentId);
            rollbackDetail = " Moved " + rec.promotedStudentId + " back to the FRONT of " +
                             course.code + " waiting queue.";
        }
    }

    // If original student had re-entered the waitlist meanwhile, clean that up first
    course.waitlist.removeById(rec.studentId);

    if (!course.isFull()) {
        course.addEnrolled(rec.studentId);
        return {true, "UNDO successful: restored " + rec.studentId + " to " + course.code +
                          "." + rollbackDetail};
    }

    // Fallback if seat was manually taken by another student after a non-promoted cancellation
    course.waitlist.enqueueFront(rec.studentId);
    return {true, "UNDO partial: " + course.code + " is currently full; placed " +
                      rec.studentId + " at the FRONT of the waiting queue."};
}

Student* RegistrationSystem::searchStudentById(const std::string& rawId) const {
    std::string normId;
    if (!normalizeStudentId(rawId, normId)) {
        return nullptr;
    }

    int n = students.size();
    if (n == 0) {
        return nullptr;
    }

    // Allocate raw pointer array, sort with manual Insertion Sort, then run manual Binary Search
    Student** arr = new Student*[n];
    int count = students.toPointerArray(arr, n);
    SearchSort::insertionSortById(arr, count);
    Student* found = SearchSort::binarySearchById(arr, count, normId);
    delete[] arr;
    return found;
}

int RegistrationSystem::searchStudentsByCourse(const std::string& rawCourseCode,
                                               Student** outArr, int maxCount) const {
    int cIdx = findCourseIndex(rawCourseCode);
    if (cIdx == -1) {
        return -1; // Signals invalid course code
    }
    return SearchSort::linearSearchByCourse(courses[cIdx], students, outArr, maxCount);
}

bool RegistrationSystem::isStudentEnrolledAnywhere(const std::string& studentId) const {
    for (int i = 0; i < courseCount; ++i) {
        if (courses[i].isEnrolled(studentId)) {
            return true;
        }
    }
    return false;
}

int RegistrationSystem::getSortedStudents(bool sortByName, bool onlyEnrolled,
                                          Student** outArr, int maxCount,
                                          SearchSort::SortAlgorithm algo) const {
    if (outArr == nullptr || maxCount <= 0 || students.isEmpty()) {
        return 0;
    }

    int written = 0;
    StudentNode* cur = students.getHead();
    while (cur != nullptr && written < maxCount) {
        if (!onlyEnrolled || isStudentEnrolledAnywhere(cur->data.id)) {
            outArr[written++] = &(cur->data);
        }
        cur = cur->next;
    }

    SearchSort::sortStudents(outArr, written, sortByName, algo);
    return written;
}

int RegistrationSystem::getStudentEnrolledCourses(const std::string& studentId,
                                                  std::string* outCodes, int maxCount) const {
    int written = 0;
    for (int i = 0; i < courseCount && written < maxCount; ++i) {
        if (courses[i].isEnrolled(studentId)) {
            outCodes[written++] = courses[i].code;
        }
    }
    return written;
}

int RegistrationSystem::getStudentWaitlistedCourses(const std::string& studentId,
                                                    std::string* outCodes, int maxCount) const {
    int written = 0;
    for (int i = 0; i < courseCount && written < maxCount; ++i) {
        if (courses[i].isWaitlisted(studentId)) {
            outCodes[written++] = courses[i].code;
        }
    }
    return written;
}

OperationResult RegistrationSystem::loadStudentsFromStream(std::istream& in) {
    int loaded = 0;
    int skipped = 0;
    std::string line;

    while (std::getline(in, line)) {
        std::string trimmed = trimString(line);
        if (trimmed.empty() || trimmed[0] == '#') {
            continue; // Skip blank lines and comments
        }

        size_t commaPos = trimmed.find(',');
        if (commaPos == std::string::npos) {
            ++skipped;
            continue;
        }

        std::string rawId = trimmed.substr(0, commaPos);
        std::string rawName = trimmed.substr(commaPos + 1);
        OperationResult res = addStudent(rawId, rawName);
        if (res.success) {
            ++loaded;
        } else {
            ++skipped;
        }
    }

    return {true, "Loaded " + std::to_string(loaded) + " student(s) from stream" +
                      (skipped > 0 ? " (" + std::to_string(skipped) + " duplicate/invalid line(s) skipped)." : ".")};
}

OperationResult RegistrationSystem::saveStudentsToStream(std::ostream& out) const {
    out << "# Format: StudentID,Full Name\n";
    int written = 0;
    StudentNode* cur = students.getHead();
    while (cur != nullptr) {
        out << cur->data.id << "," << cur->data.name << "\n";
        cur = cur->next;
        ++written;
    }
    if (!out.good()) {
        return {false, "Stream write error while saving student records."};
    }
    return {true, "Saved " + std::to_string(written) + " student(s) to stream."};
}

OperationResult RegistrationSystem::loadStudentsFromFile(const std::string& filePath) {
    std::string path = trimString(filePath);
    if (path.empty()) {
        return {false, "File path cannot be empty."};
    }

    std::ifstream fin(path);
    if (!fin.is_open()) {
        return {false, "Failed to open file for reading: '" + path + "'."};
    }

    OperationResult res = loadStudentsFromStream(fin);
    res.message = "[" + path + "] " + res.message;
    return res;
}

OperationResult RegistrationSystem::saveStudentsToFile(const std::string& filePath) const {
    std::string path = trimString(filePath);
    if (path.empty()) {
        return {false, "File path cannot be empty."};
    }

    std::ofstream fout(path);
    if (!fout.is_open()) {
        return {false, "Failed to open file for writing: '" + path + "'."};
    }

    OperationResult res = saveStudentsToStream(fout);
    res.message = "[" + path + "] " + res.message;
    return res;
}

void RegistrationSystem::clearAll() {
    students.clear();
    undoStack.clear();
    for (int i = 0; i < courseCount; ++i) {
        courses[i].resetEnrollments();
    }
}

void RegistrationSystem::loadDemoSeed() {
    clearAll();
    loadDefaultCourses();

    // 4 Team members + 4 sample Sophomore classmates
    addStudent("U2510049", "Muxamedjanov Artyom");
    addStudent("U2510042", "Sirazetdinov Asxar");
    addStudent("U2510017", "Vershkov Yan");
    addStudent("U2510025", "Bazarov Akbar");
    addStudent("U2510101", "Karimova Madina");
    addStudent("U2510102", "Alimov Jasur");
    addStudent("U2510103", "Tursunova Dilnoza");
    addStudent("U2510104", "Rustamov Sardor");

    // DS (capacity 2): 2 enrolled + 2 in FIFO waiting queue (ideal for Cancel + Undo demo)
    registerStudent("U2510049", "DS");
    registerStudent("U2510042", "DS");
    registerStudent("U2510017", "DS"); // Waitlist #1
    registerStudent("U2510025", "DS"); // Waitlist #2

    // APJ (capacity 3): 3 enrolled + 1 in waiting queue
    registerStudent("U2510017", "APJ");
    registerStudent("U2510025", "APJ");
    registerStudent("U2510101", "APJ");
    registerStudent("U2510102", "APJ"); // Waitlist #1

    // Other courses with active enrollments
    registerStudent("U2510049", "LA");
    registerStudent("U2510103", "LA");
    registerStudent("U2510042", "EM");
    registerStudent("U2510104", "AE3");
    registerStudent("U2510101", "BK1");
    registerStudent("U2510102", "CL");
}
