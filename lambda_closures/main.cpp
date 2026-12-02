#include <cassert>
#include <iostream>

// Closure factory: each returned lambda captures its own independent state
constexpr auto make_incrementer = [](int start = 0) {
    return [count = start]() mutable {
        return count++;
    };
};

int main() {
    auto inc_a = make_incrementer();
    auto inc_b = make_incrementer(100);

    for (int i = 0; i < 4; ++i) {
        const int a = inc_a();
        std::cout << "inc_a = " << a << '\n';
        assert(a == i);
    }

    // inc_b has completely independent captured state from inc_a
    const int b0 = inc_b();
    const int b1 = inc_b();
    std::cout << "inc_b = " << b0 << '\n';
    std::cout << "inc_b = " << b1 << '\n';
    assert(b0 == 100 && b1 == 101);

    return 0;
}
