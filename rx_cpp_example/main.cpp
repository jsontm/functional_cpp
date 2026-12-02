#include <rxcpp/rx.hpp>

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    const std::vector<int> ages{9, 20, 13, 4, 5, 6, 10, 28, 19, 15, 60, 23, 47, 12, 19, 99};

    int adults_count = 0;
    rxcpp::observable<>::iterate(ages)
        .filter([](int age) { return age >= 21; })
        .count()
        .subscribe(
            [&adults_count](int count) {
                adults_count = count;
                std::cout << "Ages 21 or older = " << count << '\n';
            },
            [] { std::cout << "OnCompleted (adults)\n"; }
        );

    std::vector<int> teens;
    std::cout << "Teenage ages (13..19): ";
    rxcpp::observable<>::iterate(ages)
        .filter([](int age) { return age >= 13 && age <= 19; })
        .subscribe(
            [&teens](int age) {
                teens.push_back(age);
                std::cout << age << ' ';
            },
            [] { std::cout << "\nOnCompleted (teens)\n"; }
        );

    assert(adults_count == 5);
    assert((teens == std::vector<int>{13, 19, 15, 19}));

    return 0;
}
