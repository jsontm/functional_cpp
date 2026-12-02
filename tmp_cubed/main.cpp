#include <concepts>
#include <iostream>

// Generic programming example (C++20 constrained constexpr: works at runtime AND compile time)
template <typename T>
    requires std::integral<T> || std::floating_point<T>
constexpr T cube(T value) noexcept {
    return value * value * value;
}

// Classic template metaprogramming example (executed strictly at compile time)
// Prefer `static constexpr` over the legacy C++98 `enum` hack.
template <int ToCube>
struct Cube {
    static constexpr int value = ToCube * ToCube * ToCube;
};

// C++17 variable template helper
template <int ToCube>
inline constexpr int Cube_v = Cube<ToCube>::value;

// Modern C++20 compile-time-only alternative: consteval
consteval int cube_consteval(int value) noexcept {
    return value * value * value;
}

static_assert(Cube<5>::value == 125);
static_assert(Cube_v<5> == 125);
static_assert(cube(8) == 512);
static_assert(cube_consteval(5) == 125);

int main() {
    std::cout << "8 cubed (constexpr fn)      = " << cube(8) << '\n';
    std::cout << "2.5 cubed (generic double)  = " << cube(2.5) << '\n';
    std::cout << "5 cubed (TMP Cube<5>)       = " << Cube_v<5> << '\n';
    std::cout << "5 cubed (C++20 consteval)   = " << cube_consteval(5) << '\n';
    return 0;
}
