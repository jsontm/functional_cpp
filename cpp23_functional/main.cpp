#include <algorithm>
#include <cassert>
#include <charconv>
#include <functional>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#if __has_include(<expected>)
#include <expected>
#endif

namespace {

std::optional<int> parse_positive(std::string_view text) {
    int value = 0;
    const auto* begin = text.data();
    const auto* end = text.data() + text.size();
    auto [ptr, ec] = std::from_chars(begin, end, value);
    if (ec != std::errc{} || ptr != end || value <= 0) {
        return std::nullopt;
    }
    return value;
}

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
std::expected<double, std::string> safe_divide(double num, double den) {
    if (den == 0.0) {
        return std::unexpected("division by zero");
    }
    return num / den;
}
#endif

} // namespace

int main() {
    // 1. C++23 native std::optional monadic interface: .and_then(), .transform(), .or_else()
    auto compute_discount = [](std::string_view input) -> int {
        return parse_positive(input)
            .and_then([](int qty) -> std::optional<int> {
                return (qty >= 5) ? std::optional{qty} : std::nullopt;
            })
            .transform([](int qty) { return qty * 2; })
            .or_else([] { return std::optional{0}; })
            .value();
    };

    std::cout << "C++23 std::optional monadic pipeline:\n";
    std::cout << "  qty='10'  -> discount = " << compute_discount("10") << "%\n";
    std::cout << "  qty='3'   -> discount = " << compute_discount("3") << "%\n";
    std::cout << "  qty='abc' -> discount = " << compute_discount("abc") << "%\n";
    assert(compute_discount("10") == 20);
    assert(compute_discount("3") == 0);
    assert(compute_discount("abc") == 0);

    // 2. C++23 std::ranges::fold_left & std::ranges::fold_left_first
    const std::vector<int> values{1, 2, 3, 4, 5};
    const int product = std::ranges::fold_left(values, 1, std::multiplies<>{});
    const auto max_val = std::ranges::fold_left_first(
        values, [](int a, int b) { return a > b ? a : b; }
    );
    std::cout << "\nC++23 std::ranges::fold_left product = " << product
              << ", max = " << max_val.value() << '\n';
    assert(product == 120);
    assert(max_val.value() == 5);

    // 3. C++23 std::views::zip & std::views::zip_transform (functional dot product)
    const std::vector<int> weights{2, 3, 5};
    const std::vector<int> scores{10, 20, 30};

    auto weighted = std::views::zip_transform(std::multiplies<>{}, weights, scores);
    const int dot_product = std::ranges::fold_left(weighted, 0, std::plus<>{});

    std::cout << "\nC++23 std::views::zip:\n";
    for (auto [w, s] : std::views::zip(weights, scores)) {
        std::cout << "  " << w << " * " << s << " = " << (w * s) << '\n';
    }
    std::cout << "Dot product = " << dot_product << '\n';
    assert(dot_product == 230); // 20 + 60 + 150

    // 4. C++23 std::expected (when supported by the standard library)
#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
    const auto ok_result = safe_divide(100.0, 4.0)
        .and_then([](double v) { return safe_divide(v, 5.0); })
        .transform([](double v) { return v + 1.0; });

    const auto err_result = safe_divide(100.0, 0.0)
        .transform([](double v) { return v + 1.0; });

    std::cout << "\nC++23 std::expected:\n";
    std::cout << "  (100 / 4 / 5) + 1 = " << ok_result.value() << '\n';
    std::cout << "  (100 / 0) + 1     = error: " << err_result.error() << '\n';
    assert(ok_result.has_value() && *ok_result == 6.0);
    assert(!err_result.has_value() && err_result.error() == "division by zero");
#else
    std::cout << "\nNote: std::expected is not enabled in this compiler/stdlib combination.\n";
#endif

    return 0;
}
