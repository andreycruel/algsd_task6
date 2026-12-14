#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

constexpr int NUMBER_OF_RUNS = 3;
constexpr unsigned int SIGN_BIT = 1U << (std::numeric_limits<unsigned int>::digits - 1);

bool isSorted(const std::vector<int>& numbers) {
    for (std::size_t i = 1; i < numbers.size(); ++i) {
        if (numbers[i - 1] > numbers[i]) {
            return false;
        }
    }
    return true;
}

unsigned int sortKey(int value) {
    return static_cast<unsigned int>(value) ^ SIGN_BIT;
}

unsigned int highestBitMask(const std::vector<int>& numbers, int left, int right) {
    if (left >= right) {
        return 0U;
    }

    unsigned int first = sortKey(numbers[left]);
    unsigned int differences = 0U;
    for (int i = left + 1; i <= right; ++i) {
        differences |= first ^ sortKey(numbers[i]);
    }
    if (differences == 0U) {
        return 0U;
    }

    unsigned int mask = 1U;
    while (differences > 1U) {
        differences >>= 1;
        mask <<= 1;
    }
    return mask;
}

int splitByBit(std::vector<int>& numbers, int left, int right, unsigned int mask) {
    int i = left;
    int j = right;
    while (i <= j) {
        while (i <= j && (sortKey(numbers[i]) & mask) == 0U) {
            ++i;
        }
        while (i <= j && (sortKey(numbers[j]) & mask) != 0U) {
            --j;
        }
        if (i < j) {
            std::swap(numbers[i], numbers[j]);
            ++i;
            --j;
        }
    }
    return i;
}

void bitwiseSortRange(std::vector<int>& numbers, int left, int right, unsigned int mask) {
    if (left >= right || mask == 0U) {
        return;
    }

    int middle = splitByBit(numbers, left, right, mask);
    bitwiseSortRange(numbers, left, middle - 1, mask >> 1);
    bitwiseSortRange(numbers, middle, right, mask >> 1);
}

void bitwiseSort(std::vector<int>& numbers) {
    if (numbers.size() < 2) {
        return;
    }

    int last = static_cast<int>(numbers.size()) - 1;
    int middle = splitByBit(numbers, 0, last, SIGN_BIT);
    unsigned int negativeMask = highestBitMask(numbers, 0, middle - 1);
    unsigned int nonNegativeMask = highestBitMask(numbers, middle, last);

    bitwiseSortRange(numbers, 0, middle - 1, negativeMask);
    bitwiseSortRange(numbers, middle, last, nonNegativeMask);
}

void printArray(const std::vector<int>& numbers) {
    for (int value : numbers) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

void sortUserArray() {
    int count;
    std::cout << "Enter the number of elements: ";
    if (!(std::cin >> count) || count < 0) {
        throw std::runtime_error("Invalid number of elements.");
    }

    std::vector<int> numbers(static_cast<std::size_t>(count));
    std::cout << "Enter integers: ";
    for (int& value : numbers) {
        if (!(std::cin >> value)) {
            throw std::runtime_error("Invalid element. Enter an integer.");
        }
    }

    std::cout << "Original array:";
    printArray(numbers);
    bitwiseSort(numbers);
    std::cout << "Sorted array:";
    printArray(numbers);
    std::cout << "Sorted: " << (isSorted(numbers) ? "yes" : "no") << '\n';
}

std::vector<int> readArray(const std::filesystem::path& path, int size, int limit) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open " + path.string());
    }

    int count;
    if (!(file >> count) || count != size) {
        throw std::runtime_error("Wrong array size in " + path.string());
    }

    std::vector<int> numbers(static_cast<std::size_t>(size));
    for (int& value : numbers) {
        if (!(file >> value) || value < -limit || value > limit) {
            throw std::runtime_error("Missing or invalid element in " + path.string());
        }
    }

    file >> std::ws;
    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Unexpected data or read error in " + path.string());
    }
    return numbers;
}

double measureSort(std::vector<int>& numbers) {
    auto start = std::chrono::steady_clock::now();
    bitwiseSort(numbers);
    auto finish = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(finish - start).count();
}

void runBenchmark(const std::filesystem::path& folder) {
    const int sizes[] = {10000, 100000, 1000000};
    const int limits[] = {10, 1000, 100000};
    std::ostringstream table;
    table << "|    Size | Range             |";
    for (int run = 1; run <= NUMBER_OF_RUNS; ++run) {
        table << " Run " << run << " (ms) |";
    }
    table << " Average (ms) |\n|--------:|:------------------|";
    for (int run = 1; run <= NUMBER_OF_RUNS; ++run) {
        table << "-----------:|";
    }
    table << "-------------:|\n" << std::fixed << std::setprecision(6);

    for (int size : sizes) {
        for (int limit : limits) {
            std::string name = "array_" + std::to_string(size) + "_"
                             + std::to_string(-limit) + "_" + std::to_string(limit) + ".txt";
            const std::vector<int> source = readArray(folder / name, size, limit);
            std::string range = "[" + std::to_string(-limit) + ", " + std::to_string(limit) + "]";
            table << "| " << std::setw(7) << size << " | "
                  << std::left << std::setw(17) << range << std::right << " |";

            double total = 0.0;
            for (int run = 1; run <= NUMBER_OF_RUNS; ++run) {
                std::vector<int> numbers = source;
                double milliseconds = measureSort(numbers);
                if (!isSorted(numbers)) {
                    throw std::runtime_error("Sorting failed for " + name
                                             + " on run " + std::to_string(run));
                }
                total += milliseconds;
                table << ' ' << std::setw(10) << milliseconds << " |";
            }
            table << ' ' << std::setw(12) << total / NUMBER_OF_RUNS << " |\n";
        }
    }

    std::cout << table.str();
    std::ofstream output("bitwise_sort_benchmark.md");
    if (!output) {
        throw std::runtime_error("Cannot create bitwise_sort_benchmark.md");
    }
    output << "# Bitwise sort benchmark\n\n"
           << "Each run times only the sort on a fresh copy of the input.\n\n"
           << table.str();
    output.close();
    if (!output) {
        throw std::runtime_error("Cannot write bitwise_sort_benchmark.md");
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            sortUserArray();
        } else if (std::string(argv[1]) == "--benchmark" && argc <= 3) {
            runBenchmark(argc == 3 ? argv[2] : "test_data");
        } else {
            std::cerr << "Usage: bitwise_sort [--benchmark [folder]]\n";
            return 1;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
