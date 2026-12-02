#include <cstdint>
#include <iostream>

// Classic template metaprogramming Fibonacci
// Using `static constexpr std::uint64_t` avoids C++20 `-Wdeprecated-enum-enum-conversion`
// warnings and prevents 32-bit signed integer overflow past fib(46).
template <std::size_t N>
struct Fibonacci {
    static constexpr std::uint64_t value =
        Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template <>
struct Fibonacci<0> {
    static constexpr std::uint64_t value = 0;
};

template <>
struct Fibonacci<1> {
    static constexpr std::uint64_t value = 1;
};

template <std::size_t N>
inline constexpr std::uint64_t Fibonacci_v = Fibonacci<N>::value;

// Modern C++20 consteval alternative (clean, O(N), no template instantiation explosion)
consteval std::uint64_t fibonacci_consteval(std::size_t n) noexcept {
    std::uint64_t a = 0;
    std::uint64_t b = 1;
    for (std::size_t i = 0; i < n; ++i) {
        const auto next = a + b;
        a = b;
        b = next;
    }
    return a;
}

static_assert(Fibonacci_v<0> == 0);
static_assert(Fibonacci_v<1> == 1);
static_assert(Fibonacci_v<12> == 144);
static_assert(Fibonacci_v<45> == 1134903170ULL);
static_assert(Fibonacci_v<93> == fibonacci_consteval(93));

int main() {
    std::cout << "fib(0)  = " << Fibonacci_v<0> << '\n';
    std::cout << "fib(1)  = " << Fibonacci_v<1> << '\n';
    std::cout << "fib(2)  = " << Fibonacci_v<2> << '\n';
    std::cout << "fib(3)  = " << Fibonacci_v<3> << '\n';
    std::cout << "fib(4)  = " << Fibonacci_v<4> << '\n';
    std::cout << "fib(11) = " << Fibonacci_v<11> << '\n';
    std::cout << "fib(12) = " << Fibonacci_v<12> << '\n';
    std::cout << "fib(45) = " << Fibonacci_v<45> << '\n';
    std::cout << "fib(93) = " << Fibonacci_v<93> << " (max uint64_t)\n";

    return 0;
}
