#include <cassert>
#include <iostream>

// Higher-order closure factory using C++14 generalized init-capture and C++17 constexpr lambda
constexpr auto continuous_add = [](int initial, int step) {
    return [total = initial, step]() mutable {
        total += step;
        return total;
    };
};

// Also works completely at compile time
constexpr int sample_compile_time() {
    auto acc = continuous_add(100, 5);
    (void)acc();
    return acc();
}
static_assert(sample_compile_time() == 110);

int main() {
    auto x = continuous_add(1000, 10);
    for (int expected : {1010, 1020, 1030, 1040, 1050}) {
        const int val = x();
        std::cout << val << '\n';
        assert(val == expected);
    }

    return 0;
}
