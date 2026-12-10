#include "../common/Student.h"
#include "../common/StudentIO.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

void printStudents(std::vector<Student>& students, bool useMedian) {
    std::sort(students.begin(), students.end(), [](const Student& left, const Student& right) {
        if (left.surname() != right.surname()) {
            return left.surname() < right.surname();
        }
        return left.name() < right.name();
    });
    std::cout << std::left << std::setw(18) << "Pavarde" << std::setw(18) << "Vardas"
              << std::right << std::setw(20)
              << (useMedian ? "Galutinis (Med.)" : "Galutinis (Vid.)") << '\n'
              << std::string(56, '-') << '\n';
    for (const Student& student : students) {
        std::cout << std::left << std::setw(18) << student.surname()
                  << std::setw(18) << student.name() << std::right
                  << std::fixed << std::setprecision(2) << std::setw(20)
                  << (useMedian ? student.finalMedian() : student.finalAverage()) << '\n';
    }
}

Student randomStudent(std::size_t number, std::size_t homeworkCount, std::mt19937& engine) {
    std::uniform_int_distribution<int> grade(1, 10);
    std::vector<int> homework(homeworkCount);
    for (int& value : homework) {
        value = grade(engine);
    }
    return Student("Vardas" + std::to_string(number),
                   "Pavarde" + std::to_string(number),
                   std::move(homework),
                   grade(engine));
}

} // namespace

int main() {
    try {
        std::cout << "Pasirinkite duomenu saltini:\n"
                  << "1 - ivesti ranka\n"
                  << "2 - generuoti atsitiktinius\n"
                  << "3 - nuskaityti is failo\n"
                  << "Pasirinkimas: ";
        int choice = 0;
        if (!(std::cin >> choice)) {
            throw std::runtime_error("Neteisingas pasirinkimas.");
        }

        std::vector<Student> students;
        if (choice == 1) {
            std::size_t count = 0;
            std::cout << "Studentu skaicius: ";
            if (!(std::cin >> count) || count == 0) {
                throw std::runtime_error("Studentu skaicius turi buti teigiamas.");
            }
            students.reserve(count);
            for (std::size_t i = 0; i < count; ++i) {
                Student student;
                if (!(std::cin >> student)) {
                    throw std::runtime_error("Nepavyko nuskaityti studento duomenu.");
                }
                students.push_back(std::move(student));
            }
        } else if (choice == 2) {
            std::size_t count = 0;
            std::size_t homeworkCount = 0;
            std::cout << "Studentu skaicius ir ND skaicius: ";
            if (!(std::cin >> count >> homeworkCount) || count == 0 || homeworkCount == 0) {
                throw std::runtime_error("Skaiciai turi buti teigiami.");
            }
            std::mt19937 engine(std::random_device{}());
            students.reserve(count);
            for (std::size_t i = 1; i <= count; ++i) {
                students.push_back(randomStudent(i, homeworkCount, engine));
            }
        } else if (choice == 3) {
            std::string path;
            std::cout << "Failo pavadinimas: ";
            std::cin >> path;
            students = readStudents(path);
        } else {
            throw std::runtime_error("Pasirinkimas turi buti 1, 2 arba 3.");
        }

        if (students.empty()) {
            throw std::runtime_error("Duomenu sarasas tuscias.");
        }
        std::cout << "Galutinio balo skaiciavimas: 1 - vidurkis, 2 - mediana: ";
        int method = 0;
        if (!(std::cin >> method) || (method != 1 && method != 2)) {
            throw std::runtime_error("Pasirinkite 1 (vidurkis) arba 2 (mediana).");
        }
        printStudents(students, method == 2);
    } catch (const std::exception& error) {
        std::cerr << "Klaida: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
