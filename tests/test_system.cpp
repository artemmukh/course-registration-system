/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: tests/test_system.cpp
 * Purpose: Self-contained automated unit & edge-case tests for all core DS and algorithms.
 */

#include "registration_system.h"
#include <iostream>
#include <sstream>
#include <string>

static int testsPassed = 0;
static int testsFailed = 0;

#define CHECK(cond, msg)                                                       \
    do {                                                                       \
        if (cond) {                                                            \
            ++testsPassed;                                                     \
        } else {                                                               \
            ++testsFailed;                                                     \
            std::cerr << "[FAIL] " << (msg) << " (line " << __LINE__ << ")\n"; \
        }                                                                      \
    } while (0)

static void testIdValidationAndStudents() {
    RegistrationSystem sys;

    // Invalid IDs
    CHECK(!sys.addStudent("2510049", "No Prefix").success, "ID without U rejected");
    CHECK(!sys.addStudent("U12345", "Too Short").success, "Short ID rejected");
    CHECK(!sys.addStudent("U251004A", "Non Digit").success, "Alpha in digits rejected");
    CHECK(!sys.addStudent("U2510049", "   ").success, "Empty name rejected");

    // Valid ID with lowercase normalization
    CHECK(sys.addStudent("u2510049", "Muxamedjanov Artyom").success, "Lowercase u normalized");
    CHECK(!sys.addStudent("U2510049", "Duplicate").success, "Duplicate ID rejected");
    CHECK(sys.getStudentCount() == 1, "Student count is 1");

    // Delete on non-existent and existing
    CHECK(!sys.deleteStudent("U9999999").success, "Deleting missing student fails");
    CHECK(sys.deleteStudent("U2510049").success, "Deleting existing student succeeds");
    CHECK(sys.getStudentCount() == 0, "Student count back to 0");
    CHECK(!sys.deleteStudent("U2510049").success, "Deleting from empty list fails");
}

static void testWaitlistFifoAndAtomicUndo() {
    RegistrationSystem sys;
    sys.loadDemoSeed();

    // Verify DS (cap 2) has U2510049 & U2510042 enrolled, U2510017 (#1) & U2510025 (#2) waitlisted
    const Course* ds = sys.findCourse("DS");
    CHECK(ds != nullptr, "DS course exists");
    CHECK(ds->enrolledCount == 2, "DS has 2 enrolled");
    CHECK(ds->waitlist.size() == 2, "DS has 2 waitlisted");

    // Duplicate enrollment & duplicate waitlist rejected
    CHECK(!sys.registerStudent("U2510049", "DS").success, "Duplicate enrollment rejected");
    CHECK(!sys.registerStudent("U2510017", "DS").success, "Duplicate waitlist rejected");

    // Cancel U2510049 from DS -> U2510017 must be auto-promoted (FIFO)
    CHECK(sys.cancelRegistration("U2510049", "DS").success, "Cancel enrolled succeeds");
    CHECK(!ds->isEnrolled("U2510049"), "U2510049 removed from DS");
    CHECK(ds->isEnrolled("U2510017"), "U2510017 auto-promoted from FIFO waitlist");
    CHECK(ds->waitlist.size() == 1, "DS waitlist now has 1 student");
    std::string frontId;
    CHECK(ds->waitlist.peekFront(frontId) && frontId == "U2510025", "U2510025 is now front of waitlist");

    // Atomic Undo -> U2510049 restored to DS, U2510017 moved back to FRONT ahead of U2510025
    CHECK(sys.undoLastCancellation().success, "Atomic Undo succeeds");
    CHECK(ds->isEnrolled("U2510049"), "U2510049 restored to DS");
    CHECK(!ds->isEnrolled("U2510017"), "U2510017 removed from DS");
    CHECK(ds->waitlist.size() == 2, "DS waitlist restored to size 2");
    CHECK(ds->waitlist.peekFront(frontId) && frontId == "U2510017",
          "U2510017 restored to FRONT of waitlist (FIFO preserved)");

    // Undo on empty stack -> Stack Underflow
    CHECK(!sys.undoLastCancellation().success, "Undo on empty stack returns false (Underflow)");
}

static void testCascadingDeleteAndUndoAfterDelete() {
    RegistrationSystem sys;
    sys.loadDemoSeed();

    // Delete enrolled student U2510049 -> U2510017 auto-promoted into DS
    const Course* ds = sys.findCourse("DS");
    CHECK(sys.deleteStudent("U2510049").success, "Cascading delete succeeds");
    CHECK(!ds->isEnrolled("U2510049"), "Deleted student removed from DS");
    CHECK(ds->isEnrolled("U2510017"), "Next FIFO student promoted on cascading delete");

    // Cancel U2510042, then delete U2510042, then attempt Undo -> must fail safely
    CHECK(sys.cancelRegistration("U2510042", "DS").success, "Cancel U2510042 succeeds");
    CHECK(sys.deleteStudent("U2510042").success, "Delete U2510042 succeeds");
    CHECK(!sys.undoLastCancellation().success, "Undo after student deletion fails safely");
}

static void testSearchAndSortAlgorithms() {
    RegistrationSystem sys;
    sys.loadDemoSeed();

    // Binary Search by ID
    Student* found = sys.searchStudentById("u2510025");
    CHECK(found != nullptr && found->name == "Bazarov Akbar", "Binary search finds existing student");
    CHECK(sys.searchStudentById("U9999999") == nullptr, "Binary search returns nullptr on miss");

    // Linear Search by Course
    Student* dsStudents[20];
    int dsCount = sys.searchStudentsByCourse("ds", dsStudents, 20);
    CHECK(dsCount == 2, "Linear search finds 2 students in DS");
    CHECK(sys.searchStudentsByCourse("NOPE", dsStudents, 20) == -1, "Invalid course returns -1");

    // Verify all 3 manual sorting algorithms (Insertion, Selection, Bubble) by ID and Name
    SearchSort::SortAlgorithm algos[3] = {
        SearchSort::SortAlgorithm::Insertion,
        SearchSort::SortAlgorithm::Selection,
        SearchSort::SortAlgorithm::Bubble
    };
    for (int a = 0; a < 3; ++a) {
        Student* sortedById[20];
        int n = sys.getSortedStudents(false, false, sortedById, 20, algos[a]);
        CHECK(n == 8, "All 8 demo students returned");
        bool idAscending = true;
        for (int i = 1; i < n; ++i) {
            if (sortedById[i - 1]->id > sortedById[i]->id) {
                idAscending = false;
            }
        }
        CHECK(idAscending, "Sort by ID is ascending");

        Student* sortedByName[20];
        int m = sys.getSortedStudents(true, false, sortedByName, 20, algos[a]);
        CHECK(m == 8, "All 8 students sorted by name");
        bool nameAscending = true;
        for (int i = 1; i < m; ++i) {
            if (toLowerString(sortedByName[i - 1]->name) > toLowerString(sortedByName[i]->name)) {
                nameAscending = false;
            }
        }
        CHECK(nameAscending, "Sort by Name is ascending");
    }
}

static void testStackOverflowEdgeCase() {
    UndoStack st;
    for (int i = 0; i < MAX_UNDO; ++i) {
        CHECK(st.push(UndoRecord("U2510049", "DS", "", false)), "Push within capacity succeeds");
    }
    CHECK(st.isFull(), "UndoStack reports full at MAX_UNDO");
    CHECK(!st.push(UndoRecord("U2510049", "DS", "", false)), "UndoStack rejects push on Overflow");
    UndoRecord rec;
    CHECK(st.pop(rec), "Pop from full stack succeeds");
    CHECK(!st.isFull(), "UndoStack no longer full after pop");
}

static void testStreamAndFileIO() {
    RegistrationSystem sys;

    // Load from istream (valid, comments, blank, malformed, duplicate)
    std::istringstream iss(
        "# Comment line\n"
        "\n"
        "U2510049,Muxamedjanov Artyom\n"
        "u2510042,Sirazetdinov Asxar\n"
        "BAD_LINE_WITHOUT_COMMA\n"
        "U123,Invalid ID\n"
        "U2510049,Duplicate ID\n"
    );
    CHECK(sys.loadStudentsFromStream(iss).success, "Load from istream succeeds");
    CHECK(sys.getStudentCount() == 2, "Loaded exactly 2 valid unique students from istream");

    // Save to ostream and reload into a fresh system
    std::ostringstream oss;
    CHECK(sys.saveStudentsToStream(oss).success, "Save to ostream succeeds");

    RegistrationSystem reloaded;
    std::istringstream iss2(oss.str());
    CHECK(reloaded.loadStudentsFromStream(iss2).success, "Reload from saved ostream succeeds");
    CHECK(reloaded.getStudentCount() == 2, "Reloaded system has 2 students");
    CHECK(reloaded.searchStudentById("U2510042") != nullptr, "Reloaded student U2510042 found");

    // Real file load from data/students.txt + missing file error
    RegistrationSystem fileSys;
    CHECK(!fileSys.loadStudentsFromFile("data/does_not_exist.txt").success, "Missing file fails cleanly");
    CHECK(fileSys.loadStudentsFromFile("data/students.txt").success, "Loading data/students.txt succeeds");
    CHECK(fileSys.getStudentCount() == 16, "Loaded all 16 students from data/students.txt");

    // Round-trip save to /tmp and reload
    CHECK(fileSys.saveStudentsToFile("/tmp/ds_students_test_out.txt").success, "Save to file succeeds");
    RegistrationSystem fileReload;
    CHECK(fileReload.loadStudentsFromFile("/tmp/ds_students_test_out.txt").success, "Reload saved file succeeds");
    CHECK(fileReload.getStudentCount() == 16, "Reloaded file has all 16 students");
}

int main() {
    testIdValidationAndStudents();
    testWaitlistFifoAndAtomicUndo();
    testCascadingDeleteAndUndoAfterDelete();
    testSearchAndSortAlgorithms();
    testStackOverflowEdgeCase();
    testStreamAndFileIO();

    std::cout << "========================================\n";
    std::cout << "  Tests passed: " << testsPassed << "\n";
    std::cout << "  Tests failed: " << testsFailed << "\n";
    std::cout << "========================================\n";
    return testsFailed == 0 ? 0 : 1;
}
