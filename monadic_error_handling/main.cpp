#include <cassert>
#include <charconv>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>

namespace monadic {

// Minimal C++20 Either/Result monad (conceptual predecessor to C++23's std::expected).
// Supports railway-oriented programming via transform (fmap), and_then (bind), and or_else.
template <typename T, typename E>
class Result {
public:
    static Result ok(T value) { return Result(std::in_place_index<0>, std::move(value)); }
    static Result err(E error) { return Result(std::in_place_index<1>, std::move(error)); }

    [[nodiscard]] bool has_value() const noexcept { return data_.index() == 0; }
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }

    [[nodiscard]] const T& value() const& { return std::get<0>(data_); }
    [[nodiscard]] const E& error() const& { return std::get<1>(data_); }

    [[nodiscard]] T value_or(T fallback) const {
        return has_value() ? std::get<0>(data_) : std::move(fallback);
    }

    // Functor map: Result<T, E> -> (T -> U) -> Result<U, E>
    template <typename F>
    [[nodiscard]] auto transform(F&& f) const {
        using U = std::remove_cvref_t<std::invoke_result_t<F, const T&>>;
        if (has_value()) {
            return Result<U, E>::ok(std::invoke(std::forward<F>(f), std::get<0>(data_)));
        }
        return Result<U, E>::err(std::get<1>(data_));
    }

    // Monadic bind / flatMap: Result<T, E> -> (T -> Result<U, E>) -> Result<U, E>
    template <typename F>
    [[nodiscard]] auto and_then(F&& f) const {
        using NextResult = std::remove_cvref_t<std::invoke_result_t<F, const T&>>;
        if (has_value()) {
            return std::invoke(std::forward<F>(f), std::get<0>(data_));
        }
        return NextResult::err(std::get<1>(data_));
    }

    // Error recovery: Result<T, E> -> (E -> Result<T, E>) -> Result<T, E>
    template <typename F>
    [[nodiscard]] Result or_else(F&& f) const {
        if (has_value()) {
            return *this;
        }
        return std::invoke(std::forward<F>(f), std::get<1>(data_));
    }

private:
    template <std::size_t I, typename... Args>
    explicit Result(std::in_place_index_t<I> idx, Args&&... args)
        : data_(idx, std::forward<Args>(args)...) {}

    std::variant<T, E> data_;
};

// Portable C++20 free-function monadic combinators for std::optional
template <typename T, typename F>
auto opt_and_then(const std::optional<T>& opt, F&& f) {
    using Ret = std::remove_cvref_t<std::invoke_result_t<F, const T&>>;
    return opt ? std::invoke(std::forward<F>(f), *opt) : Ret{};
}

template <typename T, typename F>
auto opt_transform(const std::optional<T>& opt, F&& f) {
    using U = std::remove_cvref_t<std::invoke_result_t<F, const T&>>;
    return opt ? std::optional<U>{std::invoke(std::forward<F>(f), *opt)} : std::nullopt;
}

} // namespace monadic

// Domain functions returning Result<T, std::string> instead of throwing exceptions
monadic::Result<int, std::string> parse_int(std::string_view text) {
    int value = 0;
    const auto* begin = text.data();
    const auto* end = text.data() + text.size();
    auto [ptr, ec] = std::from_chars(begin, end, value);
    if (ec != std::errc{} || ptr != end) {
        return monadic::Result<int, std::string>::err("Invalid integer: '" + std::string(text) + "'");
    }
    return monadic::Result<int, std::string>::ok(value);
}

monadic::Result<int, std::string> validate_port(int port) {
    if (port < 1024 || port > 65535) {
        return monadic::Result<int, std::string>::err(
            "Port out of unprivileged range [1024..65535]: " + std::to_string(port)
        );
    }
    return monadic::Result<int, std::string>::ok(port);
}

monadic::Result<std::string, std::string> build_endpoint(std::string_view raw_port) {
    return parse_int(raw_port)
        .and_then(validate_port)
        .transform([](int port) { return "https://localhost:" + std::to_string(port); });
}

int main() {
    // 1. Railway-oriented error handling with Result<T, E>
    for (std::string_view input : {"8080", "80", "not_a_port"}) {
        const auto res = build_endpoint(input);
        if (res) {
            std::cout << "Input '" << input << "' -> OK:  " << res.value() << '\n';
        } else {
            std::cout << "Input '" << input << "' -> ERR: " << res.error() << '\n';
        }
    }

    assert(build_endpoint("8080").value() == "https://localhost:8080");
    assert(!build_endpoint("80").has_value());
    assert(!build_endpoint("not_a_port").has_value());

    // Error recovery with or_else
    const auto recovered = build_endpoint("bad_port")
        .or_else([](const std::string& err) {
            std::cout << "Recovering from (" << err << ") -> using fallback port 3000\n";
            return build_endpoint("3000");
        });
    std::cout << "Recovered endpoint: " << recovered.value() << '\n';
    assert(recovered.value() == "https://localhost:3000");

    // 2. Monadic chaining over std::optional (safe division without null checks everywhere)
    auto safe_divide = [](double a, double b) -> std::optional<double> {
        return (b == 0.0) ? std::nullopt : std::optional<double>{a / b};
    };

    const auto ok_val = monadic::opt_transform(
        monadic::opt_and_then(safe_divide(100.0, 4.0), [&](double x) { return safe_divide(x, 5.0); }),
        [](double x) { return x * 2.0; }
    );
    const auto bad_val = monadic::opt_transform(
        monadic::opt_and_then(safe_divide(100.0, 0.0), [&](double x) { return safe_divide(x, 5.0); }),
        [](double x) { return x * 2.0; }
    );

    std::cout << "Optional pipeline ok:  " << ok_val.value_or(-1.0) << '\n';
    std::cout << "Optional pipeline err: " << bad_val.value_or(-1.0) << '\n';
    assert(ok_val.has_value() && *ok_val == 10.0);
    assert(!bad_val.has_value());

    return 0;
}
