/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: cli_menu.cpp
 * Purpose: Implementation of menu-driven console UI, formatted tables, and input validation.
 */

#include "cli_menu.h"
#include "team_info.h"
#include <iomanip>
#include <iostream>
#include <sstream>

CliMenu::CliMenu(RegistrationSystem& system) : sys(system) {}

std::string CliMenu::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return trimString(line);
}

bool CliMenu::readInt(const std::string& prompt, int& outValue) const {
    std::string line = readLine(prompt);
    if (line.empty()) {
        return false;
    }
    std::istringstream iss(line);
    int val = 0;
    char extra = '\0';
    if (!(iss >> val) || (iss >> extra)) {
        return false;
    }
    outValue = val;
    return true;
}

void CliMenu::printBanner() const {
    std::cout << "\n========================================================================\n";
    std::cout << "  " << TeamInfo::PROJECT_TITLE << "\n";
    std::cout << "  " << TeamInfo::UNIVERSITY << " | " << TeamInfo::SECTION << "\n";
    std::cout << "  Team: " << TeamInfo::TEAM_NAME << "\n";
    std::cout << "  Members:\n";
    for (int i = 0; i < TeamInfo::MEMBER_COUNT; ++i) {
        std::cout << "    - " << TeamInfo::MEMBERS[i] << "\n";
    }
    std::cout << "========================================================================\n";
}

void CliMenu::printMenu() const {
    std::cout << "\n------------------------------ MAIN MENU -------------------------------\n";
    std::cout << "  [Students: " << sys.getStudentCount()
              << " | Courses: " << sys.getCourseCount()
              << " | Undo Stack: " << sys.getUndoCount() << "]\n";
    std::cout << "------------------------------------------------------------------------\n";
    std::cout << "   1. Add Student Record\n";
    std::cout << "   2. Delete Student Record (cascading)\n";
    std::cout << "   3. View All Courses, Enrolled Lists & Waiting Queues\n";
    std::cout << "   4. Add New Course\n";
    std::cout << "   5. Register Student in Course (auto FIFO waitlist if full)\n";
    std::cout << "   6. Cancel Course Registration (auto-promote + push Undo)\n";
    std::cout << "   7. Undo Last Registration Cancellation (Stack)\n";
    std::cout << "   8. Search Student by ID (Binary Search)\n";
    std::cout << "   9. Search Students by Enrolled Course (Linear Search)\n";
    std::cout << "  10. Sort Students by Name or ID (Insertion / Selection / Bubble)\n";
    std::cout << "  11. Load Demo Data (7 INHA Sophomore Courses + 8 Students)\n";
    std::cout << "  12. Load Students from File (ifstream / istream)\n";
    std::cout << "  13. Save Students to File (ofstream / ostream)\n";
    std::cout << "   0. Exit\n";
    std::cout << "------------------------------------------------------------------------\n";
}

void CliMenu::printCoursesTable() const {
    std::cout << "\n"
              << std::left << std::setw(7) << "Code"
              << std::setw(34) << "Course Title"
              << std::setw(10) << "Seats"
              << std::setw(10) << "Waitlist"
              << "Status\n";
    std::cout << std::string(72, '-') << "\n";

    for (int i = 0; i < sys.getCourseCount(); ++i) {
        const Course* c = sys.getCourseAt(i);
        std::string seats = std::to_string(c->enrolledCount) + "/" + std::to_string(c->capacity);
        std::cout << std::left << std::setw(7) << c->code
                  << std::setw(34) << c->title
                  << std::setw(10) << seats
                  << std::setw(10) << c->waitlist.size()
                  << (c->isFull() ? "FULL" : "OPEN") << "\n";

        if (c->enrolledCount > 0) {
            std::cout << "       Enrolled : ";
            for (int j = 0; j < c->enrolledCount; ++j) {
                if (j > 0) std::cout << ", ";
                std::cout << c->enrolledIds[j];
            }
            std::cout << "\n";
        }
        if (!c->waitlist.isEmpty()) {
            int wCount = c->waitlist.size();
            std::string* wIds = new std::string[wCount];
            int copied = c->waitlist.toIdArray(wIds, wCount);
            std::cout << "       Waitlist : ";
            for (int j = 0; j < copied; ++j) {
                if (j > 0) std::cout << " -> ";
                std::cout << "#" << (j + 1) << " " << wIds[j];
            }
            std::cout << "\n";
            delete[] wIds;
        }
    }
}

void CliMenu::printStudentRow(const Student* student) const {
    std::string enrolled[MAX_COURSES];
    std::string waitlisted[MAX_COURSES];
    int eCount = sys.getStudentEnrolledCourses(student->id, enrolled, MAX_COURSES);
    int wCount = sys.getStudentWaitlistedCourses(student->id, waitlisted, MAX_COURSES);

    std::string eStr = "-";
    if (eCount > 0) {
        eStr.clear();
        for (int i = 0; i < eCount; ++i) {
            if (i > 0) eStr += ", ";
            eStr += enrolled[i];
        }
    }

    std::string wStr = "-";
    if (wCount > 0) {
        wStr.clear();
        for (int i = 0; i < wCount; ++i) {
            if (i > 0) wStr += ", ";
            wStr += waitlisted[i];
        }
    }

    std::cout << std::left << std::setw(11) << student->id
              << std::setw(25) << student->name
              << std::setw(20) << eStr
              << wStr << "\n";
}

void CliMenu::handleAddStudent() {
    std::string id = readLine("Enter Student ID (e.g. U2510049): ");
    std::string name = readLine("Enter Student Full Name: ");
    OperationResult res = sys.addStudent(id, name);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleDeleteStudent() {
    if (sys.getStudentCount() == 0) {
        std::cout << "[ERROR] No students in the system.\n";
        return;
    }
    std::string id = readLine("Enter Student ID to delete: ");
    OperationResult res = sys.deleteStudent(id);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleViewCourses() const {
    printCoursesTable();
}

void CliMenu::handleAddCourse() {
    std::string code = readLine("Enter Course Code (e.g. CS201): ");
    std::string title = readLine("Enter Course Title: ");
    int cap = 0;
    if (!readInt("Enter Seat Capacity (1-" + std::to_string(MAX_SEATS) + "): ", cap)) {
        std::cout << "[ERROR] Invalid integer for seat capacity.\n";
        return;
    }
    OperationResult res = sys.addCourse(code, title, cap);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleRegisterStudent() {
    if (sys.getStudentCount() == 0) {
        std::cout << "[ERROR] Add students (or load Demo Data #11) first.\n";
        return;
    }
    std::string id = readLine("Enter Student ID: ");
    std::string code = readLine("Enter Course Code (e.g. DS, APJ, LA): ");
    OperationResult res = sys.registerStudent(id, code);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleCancelRegistration() {
    if (sys.getStudentCount() == 0) {
        std::cout << "[ERROR] No students in the system.\n";
        return;
    }
    std::string id = readLine("Enter Student ID: ");
    std::string code = readLine("Enter Course Code to cancel: ");
    OperationResult res = sys.cancelRegistration(id, code);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleUndoCancellation() {
    OperationResult res = sys.undoLastCancellation();
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleSearchById() const {
    if (sys.getStudentCount() == 0) {
        std::cout << "[ERROR] Student list is empty.\n";
        return;
    }
    std::string rawId = readLine("Enter Student ID to search (Binary Search): ");
    std::string normId;
    if (!normalizeStudentId(rawId, normId)) {
        std::cout << "[ERROR] Invalid Student ID format. Expected 'U' + 7 digits.\n";
        return;
    }

    Student* s = sys.searchStudentById(normId);
    if (s == nullptr) {
        std::cout << "[INFO] Student '" << normId << "' not found.\n";
        return;
    }

    std::cout << "\nFound via Binary Search (O(log n)):\n";
    std::cout << std::left << std::setw(11) << "ID"
              << std::setw(25) << "Name"
              << std::setw(20) << "Enrolled Courses"
              << "Waitlisted\n";
    std::cout << std::string(72, '-') << "\n";
    printStudentRow(s);
}

void CliMenu::handleSearchByCourse() const {
    std::string code = readLine("Enter Course Code to search (Linear Search): ");
    int maxN = sys.getStudentCount();
    if (maxN == 0) {
        std::cout << "[INFO] No students in the system.\n";
        return;
    }

    Student** results = new Student*[maxN];
    int count = sys.searchStudentsByCourse(code, results, maxN);
    if (count == -1) {
        std::cout << "[ERROR] Course '" << toUpperString(trimString(code)) << "' not found.\n";
        delete[] results;
        return;
    }
    if (count == 0) {
        std::cout << "[INFO] No students currently enrolled in " << toUpperString(trimString(code)) << ".\n";
        delete[] results;
        return;
    }

    std::cout << "\nEnrolled students in " << toUpperString(trimString(code))
              << " (found via Linear Search, count = " << count << "):\n";
    std::cout << std::left << std::setw(11) << "ID"
              << std::setw(25) << "Name"
              << std::setw(20) << "Enrolled Courses"
              << "Waitlisted\n";
    std::cout << std::string(72, '-') << "\n";
    for (int i = 0; i < count; ++i) {
        printStudentRow(results[i]);
    }
    delete[] results;
}

void CliMenu::handleSortStudents() const {
    int total = sys.getStudentCount();
    if (total == 0) {
        std::cout << "[INFO] No students to sort.\n";
        return;
    }

    int mode = 0;
    std::cout << "Sort by:  1) Name (A-Z)   2) Student ID (ascending)\n";
    if (!readInt("Choice: ", mode) || (mode != 1 && mode != 2)) {
        std::cout << "[ERROR] Please enter 1 or 2.\n";
        return;
    }

    int scope = 0;
    std::cout << "Scope:    1) All students   2) Only students enrolled in >= 1 course\n";
    if (!readInt("Choice: ", scope) || (scope != 1 && scope != 2)) {
        std::cout << "[ERROR] Please enter 1 or 2.\n";
        return;
    }

    int algoChoice = 0;
    std::cout << "Algorithm: 1) Insertion Sort   2) Selection Sort   3) Bubble Sort\n";
    if (!readInt("Choice: ", algoChoice) || algoChoice < 1 || algoChoice > 3) {
        std::cout << "[ERROR] Please enter 1, 2, or 3.\n";
        return;
    }

    SearchSort::SortAlgorithm algo = SearchSort::SortAlgorithm::Insertion;
    const char* algoName = "Insertion Sort";
    if (algoChoice == 2) {
        algo = SearchSort::SortAlgorithm::Selection;
        algoName = "Selection Sort";
    } else if (algoChoice == 3) {
        algo = SearchSort::SortAlgorithm::Bubble;
        algoName = "Bubble Sort";
    }

    Student** arr = new Student*[total];
    int count = sys.getSortedStudents(mode == 1, scope == 2, arr, total, algo);

    if (count == 0) {
        std::cout << "[INFO] No matching students to display.\n";
        delete[] arr;
        return;
    }

    std::cout << "\nSorted via manual " << algoName << " by "
              << (mode == 1 ? "Name" : "ID") << " (" << count << " student(s)):\n";
    std::cout << std::left << std::setw(11) << "ID"
              << std::setw(25) << "Name"
              << std::setw(20) << "Enrolled Courses"
              << "Waitlisted\n";
    std::cout << std::string(72, '-') << "\n";
    for (int i = 0; i < count; ++i) {
        printStudentRow(arr[i]);
    }
    delete[] arr;
}

void CliMenu::handleLoadDemoSeed() {
    sys.loadDemoSeed();
    std::cout << "[OK] Loaded 7 INHA Sophomore courses and 8 demo students.\n";
    std::cout << "     Tip: Course 'DS' (capacity 2) is FULL with 2 students in its FIFO waitlist.\n";
    printCoursesTable();
}

void CliMenu::handleLoadFromFile() {
    std::string path = readLine("Enter file path [default: data/students.txt]: ");
    if (path.empty()) {
        path = "data/students.txt";
    }
    OperationResult res = sys.loadStudentsFromFile(path);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::handleSaveToFile() const {
    if (sys.getStudentCount() == 0) {
        std::cout << "[INFO] Student list is empty; nothing to save.\n";
        return;
    }
    std::string path = readLine("Enter output file path [default: data/students_saved.txt]: ");
    if (path.empty()) {
        path = "data/students_saved.txt";
    }
    OperationResult res = sys.saveStudentsToFile(path);
    std::cout << (res.success ? "[OK] " : "[ERROR] ") << res.message << "\n";
}

void CliMenu::run() {
    printBanner();
    while (true) {
        printMenu();
        int choice = -1;
        if (!readInt("Select an option (0-13): ", choice)) {
            if (std::cin.eof()) {
                std::cout << "\nExiting...\n";
                break;
            }
            std::cout << "[ERROR] Invalid input. Please enter a number from 0 to 13.\n";
            continue;
        }

        switch (choice) {
            case 1:  handleAddStudent(); break;
            case 2:  handleDeleteStudent(); break;
            case 3:  handleViewCourses(); break;
            case 4:  handleAddCourse(); break;
            case 5:  handleRegisterStudent(); break;
            case 6:  handleCancelRegistration(); break;
            case 7:  handleUndoCancellation(); break;
            case 8:  handleSearchById(); break;
            case 9:  handleSearchByCourse(); break;
            case 10: handleSortStudents(); break;
            case 11: handleLoadDemoSeed(); break;
            case 12: handleLoadFromFile(); break;
            case 13: handleSaveToFile(); break;
            case 0:
                std::cout << "Goodbye!\n";
                return;
            default:
                std::cout << "[ERROR] Option out of range. Choose 0 to 13.\n";
                break;
        }
    }
}
