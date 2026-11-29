/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: cli_menu.h
 * Role: Weaker #2 — Menu-driven console interface and strict input validation.
 */

#ifndef CLI_MENU_H
#define CLI_MENU_H

#include "registration_system.h"
#include <string>

class CliMenu {
private:
    RegistrationSystem& sys;

    // Input helpers (safe getline parsing so non-numeric input never breaks cin)
    std::string readLine(const std::string& prompt) const;
    bool readInt(const std::string& prompt, int& outValue) const;

    // Display helpers
    void printBanner() const;
    void printMenu() const;
    void printCoursesTable() const;
    void printStudentRow(const Student* student) const;

    // Menu actions
    void handleAddStudent();
    void handleDeleteStudent();
    void handleViewCourses() const;
    void handleAddCourse();
    void handleRegisterStudent();
    void handleCancelRegistration();
    void handleUndoCancellation();
    void handleSearchById() const;
    void handleSearchByCourse() const;
    void handleSortStudents() const;
    void handleLoadDemoSeed();
    void handleLoadFromFile();
    void handleSaveToFile() const;

public:
    explicit CliMenu(RegistrationSystem& system);
    void run();
};

#endif // CLI_MENU_H
