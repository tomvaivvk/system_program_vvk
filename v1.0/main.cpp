#include "../common/StudentIO.h"

#include <algorithm>
#include <chrono>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

namespace {

bool isUnderFive(const Student& student) {
    return student.finalAverage() < 5.0;
}

template <typename Allocator>
std::size_t studentSlotBytes(const std::vector<Student, Allocator>& students) {
    return students.capacity() * sizeof(Student);
}

template <typename Container>
std::size_t studentSlotBytes(const Container& students) {
    return students.size() * sizeof(Student);
}

template <typename Duration>
double milliseconds(Duration duration) {
    return std::chrono::duration<double, std::milli>(duration).count();
}

template <typename Container>
std::size_t estimatedPayloadBytes(const Container& students) {
    std::size_t bytes = studentSlotBytes(students);
    for (const Student& student : students) {
        bytes += student.name().capacity() + 1;
        bytes += student.surname().capacity() + 1;
        bytes += student.homework().capacity() * sizeof(int);
    }
    return bytes;
}

template <typename Container>
void writeContainer(const fs::path& path, const Container& students) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Cannot create output file: " + path.string());
    }
    output << std::left << std::setw(18) << "Pavarde" << std::setw(18) << "Vardas"
           << std::right << std::setw(16) << "Galutinis (Vid.)"
           << std::setw(18) << "Galutinis (Med.)" << '\n'
           << std::string(70, '-') << '\n';
    for (const Student& student : students) {
        output << student << '\n';
    }
    if (!output) {
        throw std::runtime_error("Error writing output file: " + path.string());
    }
}

template <typename Container>
void reportAndWrite(const std::string& label, const std::string& strategy,
                    const Container& underFive, const Container& atLeastFive,
                    std::size_t memoryBytes, const fs::path& outputDirectory) {
    fs::create_directories(outputDirectory);
    const fs::path lowPath = outputDirectory / (label + "_" + strategy + "_under5.txt");
    const fs::path highPath = outputDirectory / (label + "_" + strategy + "_atleast5.txt");
    const auto start = Clock::now();
    writeContainer(lowPath, underFive);
    writeContainer(highPath, atLeastFive);
    const double outputMs = milliseconds(Clock::now() - start);
    std::cout << label << ',' << strategy
              << ",under5=" << underFive.size()
              << ",at_least5=" << atLeastFive.size()
              << ",estimated_peak_payload_bytes=" << memoryBytes
              << ",write_ms=" << outputMs << '\n';
}

template <typename Container>
void runStrategies(const std::string& inputPath, const std::string& label, const fs::path& outputDirectory) {
    {
        auto start = Clock::now();
        Container students = readStudentsAs<Container>(inputPath);
        const double readMs = milliseconds(Clock::now() - start);
        if (students.empty()) {
            throw std::runtime_error("No student records found in: " + inputPath);
        }
        Container underFive;
        Container atLeastFive;
        start = Clock::now();
        for (const Student& student : students) {
            if (isUnderFive(student)) {
                underFive.push_back(student);
            } else {
                atLeastFive.push_back(student);
            }
        }
        const double splitMs = milliseconds(Clock::now() - start);
        const std::size_t memoryBytes = estimatedPayloadBytes(students)
                                      + estimatedPayloadBytes(underFive)
                                      + estimatedPayloadBytes(atLeastFive);
        std::cout << label << ",copy_to_two_containers,read_ms=" << readMs
                  << ",split_ms=" << splitMs << '\n';
        reportAndWrite(label, "copy", underFive, atLeastFive, memoryBytes, outputDirectory);
    }

    {
        auto start = Clock::now();
        Container students = readStudentsAs<Container>(inputPath);
        const double readMs = milliseconds(Clock::now() - start);
        if (students.empty()) {
            throw std::runtime_error("No student records found in: " + inputPath);
        }
        Container underFive;
        start = Clock::now();
        const auto newEnd = std::remove_if(students.begin(), students.end(), [&underFive](Student& student) {
            if (isUnderFive(student)) {
                underFive.push_back(std::move(student));
                return true;
            }
            return false;
        });
        students.erase(newEnd, students.end());
        const double splitMs = milliseconds(Clock::now() - start);
        const std::size_t memoryBytes = estimatedPayloadBytes(students) + estimatedPayloadBytes(underFive);
        std::cout << label << ",move_and_erase,read_ms=" << readMs
                  << ",split_ms=" << splitMs << '\n';
        reportAndWrite(label, "move_erase", underFive, students, memoryBytes, outputDirectory);
    }
}

void compareVectorAlgorithms(const std::string& inputPath) {
    const std::vector<Student> source = readStudentsAs<std::vector<Student>>(inputPath);
    if (source.empty()) {
        throw std::runtime_error("No student records found in: " + inputPath);
    }

    {
        std::vector<Student> low;
        std::vector<Student> high;
        const auto start = Clock::now();
        for (const Student& student : source) {
            (isUnderFive(student) ? low : high).push_back(student);
        }
        std::cout << "vector,loop_copy,split_ms=" << milliseconds(Clock::now() - start)
                  << ",estimated_payload_bytes="
                  << estimatedPayloadBytes(source) + estimatedPayloadBytes(low) + estimatedPayloadBytes(high)
                  << '\n';
    }
    {
        std::vector<Student> partitioned = source;
        const auto start = Clock::now();
        const auto boundary = std::partition(partitioned.begin(), partitioned.end(), isUnderFive);
        std::vector<Student> low(partitioned.begin(), boundary);
        std::vector<Student> high(boundary, partitioned.end());
        std::cout << "vector,partition,split_ms=" << milliseconds(Clock::now() - start)
                  << ",estimated_payload_bytes="
                  << estimatedPayloadBytes(source) + estimatedPayloadBytes(partitioned)
                     + estimatedPayloadBytes(low) + estimatedPayloadBytes(high)
                  << '\n';
    }
    {
        std::vector<Student> partitioned = source;
        const auto start = Clock::now();
        const auto boundary = std::stable_partition(partitioned.begin(), partitioned.end(), isUnderFive);
        std::vector<Student> low(partitioned.begin(), boundary);
        std::vector<Student> high(boundary, partitioned.end());
        std::cout << "vector,stable_partition,split_ms=" << milliseconds(Clock::now() - start)
                  << ",estimated_payload_bytes="
                  << estimatedPayloadBytes(source) + estimatedPayloadBytes(partitioned)
                     + estimatedPayloadBytes(low) + estimatedPayloadBytes(high)
                  << '\n';
    }
}

void runSelected(const std::string& inputPath, const std::string& selected, const fs::path& outputDirectory) {
    if (selected == "all" || selected == "vector") {
        runStrategies<std::vector<Student>>(inputPath, "vector", outputDirectory);
    }
    if (selected == "all" || selected == "list") {
        runStrategies<std::list<Student>>(inputPath, "list", outputDirectory);
    }
    if (selected == "all" || selected == "deque") {
        runStrategies<std::deque<Student>>(inputPath, "deque", outputDirectory);
    }
    if (selected == "all" || selected == "vector") {
        compareVectorAlgorithms(inputPath);
    }
    if (selected != "all" && selected != "vector" && selected != "list" && selected != "deque") {
        throw std::invalid_argument("Container must be all, vector, list or deque.");
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc < 3 || argc > 4) {
            std::cerr << "Usage: optimize <input-file> <all|vector|list|deque> [output-directory]\n";
            return 2;
        }
        const fs::path outputDirectory = argc == 4 ? fs::path(argv[3]) : fs::path("results_v1");
        std::cout << "container,strategy,metrics\n";
        runSelected(argv[1], argv[2], outputDirectory);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
