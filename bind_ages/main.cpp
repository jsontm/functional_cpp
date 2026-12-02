#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <ranges>
#include <vector>

bool at_least(int value, int threshold) {
    return value >= threshold;
}

int main() {
    const std::vector<int> ages{9, 20, 13, 4, 5, 6, 10, 28, 19, 15, 60, 23, 47, 12, 19, 99};

    // Imperative approach
    std::ptrdiff_t over21 = 0;
    for (int age : ages) {
        if (age >= 21) {
            ++over21;
        }
    }
    std::cout << "Imperative count (age >= 21)         = " << over21 << '\n';

    // Classic functional approach (C++11): std::count_if + std::bind
    const auto bound_count = std::count_if(
        ages.begin(), ages.end(),
        std::bind(&at_least, std::placeholders::_1, 21)
    );
    std::cout << "std::bind count (age >= 21)          = " << bound_count << '\n';

    // Modern C++20 approach: std::ranges::count_if + lambda
    const auto lambda_count = std::ranges::count_if(
        ages, [](int age) { return age >= 21; }
    );
    std::cout << "C++20 ranges + lambda (age >= 21)    = " << lambda_count << '\n';

    // Modern C++20 partial application: std::bind_front with std::less_equal<>
    // std::less_equal<>{}(21, age) checks 21 <= age (i.e. age >= 21)
    const auto bind_front_count = std::ranges::count_if(
        ages, std::bind_front(std::less_equal<>{}, 21)
    );
    std::cout << "C++20 std::bind_front (age >= 21)    = " << bind_front_count << '\n';

    assert(over21 == 5);
    assert(bound_count == over21);
    assert(lambda_count == over21);
    assert(bind_front_count == over21);

    return 0;
}
