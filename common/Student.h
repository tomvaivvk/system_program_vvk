#ifndef STUDENT_H
#define STUDENT_H

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Student {
public:
    Student() : exam_(0) {}

    Student(std::string name, std::string surname, std::vector<int> homework, int exam)
        : name_(std::move(name)),
          surname_(std::move(surname)),
          homework_(std::move(homework)),
          exam_(exam) {
        validateGrades(homework_, exam_);
    }

    Student(const Student& other)
        : name_(other.name_),
          surname_(other.surname_),
          homework_(other.homework_),
          exam_(other.exam_) {}

    Student& operator=(const Student& other) {
        if (this != &other) {
            name_ = other.name_;
            surname_ = other.surname_;
            homework_ = other.homework_;
            exam_ = other.exam_;
        }
        return *this;
    }

    ~Student() = default;

    const std::string& name() const { return name_; }
    const std::string& surname() const { return surname_; }
    const std::vector<int>& homework() const { return homework_; }
    int exam() const { return exam_; }

    double homeworkAverage() const {
        if (homework_.empty()) {
            return 0.0;
        }
        int sum = 0;
        for (int grade : homework_) {
            sum += grade;
        }
        return static_cast<double>(sum) / homework_.size();
    }

    double homeworkMedian() const {
        if (homework_.empty()) {
            return 0.0;
        }
        std::vector<int> sorted = homework_;
        const auto middle = sorted.begin() + sorted.size() / 2;
        std::nth_element(sorted.begin(), middle, sorted.end());
        if (sorted.size() % 2 != 0) {
            return *middle;
        }
        const int upper = *middle;
        const int lower = *std::max_element(sorted.begin(), middle);
        return (lower + upper) / 2.0;
    }

    double finalAverage() const {
        return 0.4 * homeworkAverage() + 0.6 * exam_;
    }

    double finalMedian() const {
        return 0.4 * homeworkMedian() + 0.6 * exam_;
    }

    friend std::istream& operator>>(std::istream& in, Student& student) {
        std::string name;
        std::string surname;
        std::size_t count = 0;
        std::cout << "Vardas ir pavarde: ";
        if (!(in >> name >> surname)) {
            return in;
        }
        std::cout << "Namų darbų skaičius: ";
        if (!(in >> count) || count == 0) {
            in.setstate(std::ios::failbit);
            return in;
        }
        std::vector<int> homework(count);
        for (std::size_t i = 0; i < count; ++i) {
            std::cout << "ND" << (i + 1) << " (0-10): ";
            if (!(in >> homework[i]) || homework[i] < 0 || homework[i] > 10) {
                in.setstate(std::ios::failbit);
                return in;
            }
        }
        int exam = 0;
        std::cout << "Egzamino balas (0-10): ";
        if (!(in >> exam) || exam < 0 || exam > 10) {
            in.setstate(std::ios::failbit);
            return in;
        }
        student = Student(name, surname, std::move(homework), exam);
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const Student& student) {
        return out << std::left << std::setw(18) << student.surname_
                   << std::setw(18) << student.name_
                   << std::right << std::fixed << std::setprecision(2)
                   << std::setw(16) << student.finalAverage()
                   << std::setw(18) << student.finalMedian();
    }

private:
    static void validateGrades(const std::vector<int>& homework, int exam) {
        if (homework.empty() || exam < 0 || exam > 10) {
            throw std::invalid_argument("Student must have homework and a grade in [0, 10].");
        }
        for (int grade : homework) {
            if (grade < 0 || grade > 10) {
                throw std::invalid_argument("Grade must be in [0, 10].");
            }
        }
    }

    std::string name_;
    std::string surname_;
    std::vector<int> homework_;
    int exam_;
};

#endif
