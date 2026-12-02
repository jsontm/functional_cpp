#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include <cstdint>

namespace {

// Tail-recursive helper: O(n) time, pure, and constexpr-friendly
constexpr std::uint64_t fibonacci_tail(unsigned int n, std::uint64_t a, std::uint64_t b) noexcept {
    return (n == 0) ? a : fibonacci_tail(n - 1, b, a + b);
}

constexpr std::uint64_t fibonacci(unsigned int n) noexcept {
    return fibonacci_tail(n, 0, 1);
}

} // namespace

TEST_CASE("Fibonacci series base and small values", "[fibonacci]") {
    REQUIRE(fibonacci(0) == 0);
    REQUIRE(fibonacci(1) == 1);
    REQUIRE(fibonacci(2) == 1);
    REQUIRE(fibonacci(3) == 2);
    REQUIRE(fibonacci(4) == 3);
    REQUIRE(fibonacci(5) == 5);
    REQUIRE(fibonacci(12) == 144);
}

TEST_CASE("Fibonacci handles larger indices efficiently without 32-bit overflow", "[fibonacci]") {
    REQUIRE(fibonacci(45) == 1134903170ULL);
    REQUIRE(fibonacci(50) == 12586269025ULL);
    REQUIRE(fibonacci(93) == 12200160415121876738ULL);
}

TEST_CASE("Fibonacci is usable at compile time", "[fibonacci][constexpr]") {
    STATIC_REQUIRE(fibonacci(0) == 0);
    STATIC_REQUIRE(fibonacci(12) == 144);
    STATIC_REQUIRE(fibonacci(45) == 1134903170ULL);
}
