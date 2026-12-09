#include <algorithm>
#include <iostream>
#include <vector>

bool isSorted(const std::vector<int>& numbers) {
    for (std::size_t i = 1; i < numbers.size(); ++i) {
        if (numbers[i - 1] > numbers[i]) {
            return false;
        }
    }
    return true;
}

unsigned int highestBitMask(const std::vector<int>& numbers) {
    unsigned int maximum = 0U;
    for (int value : numbers) {
        if (static_cast<unsigned int>(value) > maximum) {
            maximum = static_cast<unsigned int>(value);
        }
    }

    unsigned int mask = 1U;
    while (maximum > 1U) {
        maximum >>= 1;
        mask <<= 1;
    }
    return mask;
}

void bitwiseSortRange(std::vector<int>& numbers, int left, int right, unsigned int mask) {
    if (left >= right || mask == 0U) {
        return;
    }

    int i = left;
    int j = right;
    while (i <= j) {
        while (i <= j && (static_cast<unsigned int>(numbers[i]) & mask) == 0U) {
            ++i;
        }
        while (i <= j && (static_cast<unsigned int>(numbers[j]) & mask) != 0U) {
            --j;
        }
        if (i < j) {
            std::swap(numbers[i], numbers[j]);
            ++i;
            --j;
        }
    }

    bitwiseSortRange(numbers, left, j, mask >> 1);
    bitwiseSortRange(numbers, i, right, mask >> 1);
}

void bitwiseSort(std::vector<int>& numbers) {
    if (numbers.size() < 2) {
        return;
    }
    unsigned int mask = highestBitMask(numbers);
    bitwiseSortRange(numbers, 0, static_cast<int>(numbers.size()) - 1, mask);
}

void printArray(const std::vector<int>& numbers) {
    for (int value : numbers) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

int main() {
    int count;
    std::cout << "Enter the number of elements: ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid number of elements.\n";
        return 1;
    }

    std::vector<int> numbers(static_cast<std::size_t>(count));
    std::cout << "Enter non-negative integers: ";
    for (int& value : numbers) {
        if (!(std::cin >> value) || value < 0) {
            std::cerr << "Invalid element. Enter a non-negative integer.\n";
            return 1;
        }
    }

    std::cout << "Original array:";
    printArray(numbers);
    bitwiseSort(numbers);
    std::cout << "Sorted array:";
    printArray(numbers);
    std::cout << "Sorted: " << (isSorted(numbers) ? "yes" : "no") << '\n';
    return 0;
}
