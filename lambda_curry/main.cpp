#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <utility>

// Manual currying with nested generic lambdas (C++14/17 constexpr)
constexpr auto add_curry = [](auto a) {
    return [a = std::move(a)](auto b) {
        return [a, b = std::move(b)](auto c) {
            return a + b + c;
        };
    };
};

// Reusable generic currying helper (C++20):
// If F is already invocable with the accumulated arguments, invoke it;
// otherwise return a const-callable closure capturing the arguments so far.
namespace functional {

template <typename F, typename... Captured>
constexpr auto curry_impl(F fn, Captured... captured) {
    if constexpr (std::invocable<const F&, const Captured&...>) {
        return std::invoke(fn, captured...);
    } else {
        return [fn = std::move(fn), ... captured = std::move(captured)](auto next) {
            return curry_impl(fn, captured..., std::move(next));
        };
    }
}

template <typename F>
constexpr auto curry(F fn) {
    return [fn = std::move(fn)](auto first) {
        return curry_impl(fn, std::move(first));
    };
}

} // namespace functional

static_assert(add_curry(1)(10)(100) == 111);
static_assert(add_curry(990000)(9900)(99) == 999999);

int main() {
    // Step-by-step partial application
    const auto added1 = add_curry(1);
    const auto added2 = added1(10);
    const auto add_results = added2(100);
    std::cout << "Step-by-step int result:    " << add_results << '\n';
    assert(add_results == 111);

    // Chained curried call
    const auto all_at_once = add_curry(990000)(9900)(99);
    std::cout << "Chained int result:         " << all_at_once << '\n';
    assert(all_at_once == 999999);

    // Works generically for any type supporting operator+
    const auto sentence = add_curry(std::string{"Functional "})(std::string{"Modern "})(std::string{"C++"});
    std::cout << "Generic string curry:       " << sentence << '\n';
    assert(sentence == "Functional Modern C++");

    // Reusable generic curry combinator on a multi-argument function
    auto multiply_add = [](int a, int b, int c) { return a * b + c; };
    auto curried = functional::curry(multiply_add);
    auto times_ten_plus = curried(10)(5);
    const int generic_result = times_ten_plus(7);
    std::cout << "Generic curry(a*b+c):       " << generic_result << '\n';
    assert(generic_result == 57);

    return 0;
}
