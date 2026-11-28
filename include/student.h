/*
 * Team: asxar tamaev | Section 2 | SOCIE, INHA University in Tashkent
 * Members: U2510049 Muxamedjanov Artyom, U2510042 Sirazetdinov Asxar,
 *          U2510017 Vershkov Yan, U2510025 Bazarov Akbar
 *
 * File: student.h
 * Purpose: Student record struct and INHA Student ID (U + 7 digits) validation.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <cctype>
#include <string>

struct Student {
    std::string id;   // Format: U + 7 digits, e.g. U2510049
    std::string name; // Full name, e.g. Muxamedjanov Artyom
};

// Trims leading and trailing ASCII whitespace.
inline std::string trimString(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

// Converts an ASCII string to uppercase.
inline std::string toUpperString(const std::string& s) {
    std::string result = s;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

// Converts an ASCII string to lowercase (used for case-insensitive name sorting).
inline std::string toLowerString(const std::string& s) {
    std::string result = s;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

// Validates and normalizes an INHA Student ID (format: U followed by 7 digits, e.g. U2510049).
inline bool normalizeStudentId(const std::string& raw, std::string& normalized) {
    std::string trimmed = trimString(raw);
    if (trimmed.size() != 8) {
        return false;
    }
    char prefix = static_cast<char>(std::toupper(static_cast<unsigned char>(trimmed[0])));
    if (prefix != 'U') {
        return false;
    }
    for (size_t i = 1; i < 8; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(trimmed[i]))) {
            return false;
        }
    }
    normalized = trimmed;
    normalized[0] = 'U';
    return true;
}

#endif // STUDENT_H
