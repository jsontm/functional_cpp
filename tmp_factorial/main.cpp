#include <cassert>
#include <cstdint>
#include <iostream>

// Tail-recursive implementation (constexpr: works at both compile time and runtime)
constexpr std::uint64_t factorial(unsigned int input, std::uint64_t acc = 1) noexcept {
    return (input <= 1) ? acc : factorial(input - 1, acc * input);
}

// Template metaprogramming implementation
// There is no runtime branching in classic TMP, so we use template specialization.
// Using unsigned std::size_t prevents negative instantiations, and specializing on 0 handles 0! = 1.
template <std::size_t Input, std::uint64_t Acc = 1>
struct Factorial : Factorial<Input - 1, Input * Acc> {};

template <std::uint64_t Acc>
struct Factorial<0, Acc> {
    static constexpr std::uint64_t value = Acc;
};

template <std::size_t Input>
inline constexpr std::uint64_t Factorial_v = Factorial<Input>::value;

// Modern C++20 consteval alternative
consteval std::uint64_t factorial_consteval(unsigned int n) noexcept {
    return factorial(n);
}

static_assert(Factorial_v<0> == 1);
static_assert(Factorial_v<1> == 1);
static_assert(Factorial_v<4> == 24);
static_assert(Factorial_v<5> == 120);
static_assert(Factorial_v<20> == 2432902008176640000ULL);
static_assert(factorial_consteval(5) == 120);

int main() {
    std::cout << "0! (TMP)       = " << Factorial_v<0> << '\n';
    std::cout << "4! (TMP)       = " << Factorial_v<4> << '\n';
    std::cout << "5! (TMP)       = " << Factorial_v<5> << '\n';
    std::cout << "5! (constexpr) = " << factorial(5) << '\n';
    std::cout << "20! (uint64_t) = " << Factorial_v<20> << '\n';

    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    return 0;
}
