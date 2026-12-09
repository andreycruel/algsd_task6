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

    std::cout << "Sorted: " << (isSorted(numbers) ? "yes" : "no") << '\n';
    return 0;
}
