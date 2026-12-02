#include <cassert>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <utility>

namespace functional {

// Right-to-left mathematical composition: compose(f, g)(x) == f(g(x))
template <typename F>
constexpr auto compose(F f) {
    return f;
}

template <typename F, typename... Rest>
constexpr auto compose(F f, Rest... rest) {
    return [f = std::move(f), tail = compose(std::move(rest)...)](auto&&... args) -> decltype(auto) {
        return std::invoke(f, std::invoke(tail, std::forward<decltype(args)>(args)...));
    };
}

// Left-to-right data-flow pipeline: pipe(f, g, h)(x) == h(g(f(x)))
template <typename F>
constexpr auto pipe(F f) {
    return f;
}

template <typename F, typename... Rest>
constexpr auto pipe(F f, Rest... rest) {
    return [f = std::move(f), next = pipe(std::move(rest)...)](auto&&... args) -> decltype(auto) {
        return std::invoke(next, std::invoke(f, std::forward<decltype(args)>(args)...));
    };
}

// Flip reverses the argument order of a binary callable: flip(f)(a, b) == f(b, a)
template <typename F>
constexpr auto flip(F f) {
    return [f = std::move(f)](auto&& a, auto&& b) -> decltype(auto) {
        return std::invoke(f, std::forward<decltype(b)>(b), std::forward<decltype(a)>(a));
    };
}

// Memoization combinator for pure monomorphic callables (per-instance cache via std::function CTAD)
template <typename R, typename... Args>
auto make_memoized(std::function<R(Args...)> fn) {
    return [fn = std::move(fn),
            cache = std::map<std::tuple<std::decay_t<Args>...>, R>{}](Args... args) mutable -> R {
        auto key = std::make_tuple(args...);
        if (auto it = cache.find(key); it != cache.end()) {
            return it->second;
        }
        auto [it, _] = cache.emplace(std::move(key), fn(args...));
        return it->second;
    };
}

template <typename F>
auto memoize(F&& f) {
    return make_memoized(std::function{std::forward<F>(f)});
}

} // namespace functional

constexpr int add_one(int x) noexcept { return x + 1; }
constexpr int square(int x) noexcept { return x * x; }
constexpr int double_it(int x) noexcept { return x * 2; }

// Compile-time verification of compose, pipe, and flip
static_assert(functional::compose(double_it, square, add_one)(4) == 50); // 2 * ((4 + 1)^2)
static_assert(functional::pipe(add_one, square, double_it)(4) == 50);    // ((4 + 1)^2) * 2
static_assert(functional::flip(std::minus<>{})(3, 10) == 7);             // 10 - 3

int main() {
    // 1. compose (right-to-left) vs pipe (left-to-right)
    constexpr auto composed = functional::compose(double_it, square, add_one);
    constexpr auto piped = functional::pipe(add_one, square, double_it);

    std::cout << "compose(double, square, +1)(4) = " << composed(4) << '\n';
    std::cout << "pipe(+1, square, double)(4)    = " << piped(4) << '\n';
    assert(composed(4) == 50);
    assert(piped(4) == 50);

    // 2. Heterogeneous pipeline transforming int -> double -> std::string
    const auto format_price = functional::pipe(
        [](int cents) { return cents / 100.0; },
        [](double dollars) { return dollars * 1.10; }, // add 10% tax
        [](double total) { return "$" + std::to_string(static_cast<int>(total)); }
    );
    const auto formatted = format_price(2000); // $20.00 + 10% = $22
    std::cout << "Formatted price with tax:        " << formatted << '\n';
    assert(formatted == "$22");

    // 3. flip + std::bind_front to partially apply the second argument
    // subtract_five(x) == x - 5 == flip(minus)(5, x)
    const auto subtract_five = std::bind_front(functional::flip(std::minus<>{}), 5);
    std::cout << "subtract_five(17)              = " << subtract_five(17) << '\n';
    assert(subtract_five(17) == 12);

    // 4. Memoizing an expensive pure computation
    int compute_calls = 0;
    auto slow_cube = functional::memoize([&compute_calls](int x) {
        ++compute_calls;
        return x * x * x;
    });

    const int first = slow_cube(9);
    const int second = slow_cube(9); // Cache hit!
    const int third = slow_cube(4);  // Cache miss
    std::cout << "memoized cube(9) = " << first << ", cube(4) = " << third
              << " (actual computations: " << compute_calls << ")\n";

    assert(first == 729 && second == 729 && third == 64);
    assert(compute_calls == 2);

    return 0;
}
