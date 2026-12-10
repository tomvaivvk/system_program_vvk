#ifndef STUDENT_IO_H
#define STUDENT_IO_H

#include "Student.h"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

inline bool isStudentHeader(const std::string& first, const std::string& second) {
    const auto lowercase = [](std::string value) {
        for (char& character : value) {
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
        }
        return value;
    };
    const std::string firstLower = lowercase(first);
    const std::string secondLower = lowercase(second);
    const bool firstIsName = firstLower == "vardas";
    const bool secondIsName = secondLower == "vardas";
    const bool firstIsSurname = firstLower == "pavarde" || firstLower == "pavardė";
    const bool secondIsSurname = secondLower == "pavarde" || secondLower == "pavardė";
    return (firstIsName && secondIsSurname) || (firstIsSurname && secondIsName);
}

template <typename Container>
Container readStudentsAs(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open input file: " + path);
    }

    Container students;
    std::string line;
    std::size_t lineNumber = 0;
    bool firstContentLine = true;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }
        std::istringstream row(line);
        std::string name;
        std::string surname;
        if (!(row >> name >> surname)) {
            throw std::runtime_error("Malformed student record on line " + std::to_string(lineNumber));
        }
        if (firstContentLine && isStudentHeader(name, surname)) {
            firstContentLine = false;
            continue;
        }
        firstContentLine = false;

        std::vector<int> values;
        int grade = 0;
        while (row >> grade) {
            if (grade < 0 || grade > 10) {
                throw std::runtime_error("Invalid grade on line " + std::to_string(lineNumber));
            }
            values.push_back(grade);
        }
        if (!row.eof() || values.size() < 2) {
            throw std::runtime_error("Malformed student record on line " + std::to_string(lineNumber));
        }

        const int exam = values.back();
        values.pop_back();
        students.emplace_back(name, surname, std::move(values), exam);
    }
    if (!input.eof()) {
        throw std::runtime_error("Error while reading input file: " + path);
    }
    return students;
}

inline std::vector<Student> readStudents(const std::string& path) {
    return readStudentsAs<std::vector<Student>>(path);
}

inline void writeStudents(const std::string& path, const std::vector<Student>& students) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Cannot create output file: " + path);
    }
    output << std::left << std::setw(18) << "Pavarde" << std::setw(18) << "Vardas"
           << std::right << std::setw(16) << "Galutinis (Vid.)"
           << std::setw(18) << "Galutinis (Med.)" << '\n';
    output << std::string(70, '-') << '\n';
    for (const Student& student : students) {
        output << student << '\n';
    }
    if (!output) {
        throw std::runtime_error("Error while writing output file: " + path);
    }
}

#endif
