#include "../common/StudentIO.h"

#include <chrono>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <random>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

namespace {

const std::size_t dataSizes[] = {1000, 10000, 100000, 1000000, 10000000};

template <typename Duration>
double milliseconds(Duration duration) {
    return std::chrono::duration<double, std::milli>(duration).count();
}

template <typename Container>
void writeContainer(const std::string& path, const Container& students) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Cannot create output file: " + path);
    }
    output << std::left << std::setw(18) << "Pavarde" << std::setw(18) << "Vardas"
           << std::right << std::setw(16) << "Galutinis (Vid.)"
           << std::setw(18) << "Galutinis (Med.)" << '\n'
           << std::string(70, '-') << '\n';
    for (const Student& student : students) {
        output << student << '\n';
    }
    if (!output) {
        throw std::runtime_error("Error writing output file: " + path);
    }
}

void generateFiles(const fs::path& directory) {
    fs::create_directories(directory);
    std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<int> grade(1, 10);
    const std::size_t homeworkCount = 10;

    for (std::size_t count : dataSizes) {
        const fs::path path = directory / ("studentai_" + std::to_string(count) + ".txt");
        const auto start = Clock::now();
        std::ofstream output(path);
        if (!output) {
            throw std::runtime_error("Cannot create dataset: " + path.string());
        }
        output << "Vardas Pavarde";
        for (std::size_t i = 1; i <= homeworkCount; ++i) {
            output << " ND" << i;
        }
        output << " Egz\n";

        for (std::size_t i = 1; i <= count; ++i) {
            output << "Vardas" << i << " Pavarde" << i;
            for (std::size_t j = 0; j < homeworkCount; ++j) {
                output << ' ' << grade(engine);
            }
            output << ' ' << grade(engine) << '\n';
        }
        output.close();
        if (!output) {
            throw std::runtime_error("Error writing dataset: " + path.string());
        }
        std::cout << "Created " << path.string() << " (" << count
                  << " records), ms=" << milliseconds(Clock::now() - start) << '\n';
    }
}

template <typename Container>
void benchmark(const std::string& inputPath, const fs::path& outputDirectory, const std::string& label) {
    auto start = Clock::now();
    Container students = readStudentsAs<Container>(inputPath);
    const double readMs = milliseconds(Clock::now() - start);
    if (students.empty()) {
        throw std::runtime_error("No student records found in: " + inputPath);
    }

    Container underFive;
    Container atLeastFive;
    start = Clock::now();
    std::copy_if(students.begin(), students.end(), std::back_inserter(underFive),
                 [](const Student& student) { return student.finalAverage() < 5.0; });
    std::copy_if(students.begin(), students.end(), std::back_inserter(atLeastFive),
                 [](const Student& student) { return student.finalAverage() >= 5.0; });
    const double splitMs = milliseconds(Clock::now() - start);

    fs::create_directories(outputDirectory);
    const std::string stem = fs::path(inputPath).stem().string() + "_" + label;
    start = Clock::now();
    writeContainer((outputDirectory / (stem + "_under5.txt")).string(), underFive);
    writeContainer((outputDirectory / (stem + "_atleast5.txt")).string(), atLeastFive);
    const double outputMs = milliseconds(Clock::now() - start);

    std::cout << label << ": records=" << students.size()
              << ", under5=" << underFive.size()
              << ", at-least-5=" << atLeastFive.size()
              << ", read_ms=" << readMs
              << ", split_ms=" << splitMs
              << ", output_ms=" << outputMs << '\n';
}

void runSelected(const std::string& inputPath, const std::string& selected, const fs::path& outputDirectory) {
    if (selected == "all" || selected == "vector") {
        benchmark<std::vector<Student>>(inputPath, outputDirectory, "vector");
    }
    if (selected == "all" || selected == "list") {
        benchmark<std::list<Student>>(inputPath, outputDirectory, "list");
    }
    if (selected == "all" || selected == "deque") {
        benchmark<std::deque<Student>>(inputPath, outputDirectory, "deque");
    }
    if (selected != "all" && selected != "vector" && selected != "list" && selected != "deque") {
        throw std::invalid_argument("Container must be all, vector, list or deque.");
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc >= 2 && std::string(argv[1]) == "generate") {
            generateFiles(argc >= 3 ? fs::path(argv[2]) : fs::path("data"));
            return 0;
        }
        if (argc < 3 || argc > 4) {
            std::cerr << "Usage:\n"
                      << "  benchmark generate [directory]\n"
                      << "  benchmark <input-file> <all|vector|list|deque> [output-directory]\n";
            return 2;
        }
        const fs::path outputDirectory = argc == 4 ? fs::path(argv[3]) : fs::path("results");
        runSelected(argv[1], argv[2], outputDirectory);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
