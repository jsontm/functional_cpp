#include <cassert>
#include <cmath>
#include <iostream>
#include <numbers>
#include <string>
#include <variant>
#include <vector>

// Canonical C++17/20 overloaded visitor pattern for exhaustive pattern matching on std::variant
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
// Deduction guide (implicit in C++20 for aggregates, included for C++17 portability)
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

// --- Example 1: Sum type (tagged union) for geometric shapes ---
struct Circle {
    double radius;
};

struct Rectangle {
    double width;
    double height;
};

struct Triangle {
    double base;
    double height;
};

using Shape = std::variant<Circle, Rectangle, Triangle>;

[[nodiscard]] double area(const Shape& shape) {
    return std::visit(
        overloaded{
            [](const Circle& c) { return std::numbers::pi * c.radius * c.radius; },
            [](const Rectangle& r) { return r.width * r.height; },
            [](const Triangle& t) { return 0.5 * t.base * t.height; },
        },
        shape
    );
}

[[nodiscard]] std::string describe(const Shape& shape) {
    return std::visit(
        overloaded{
            [](const Circle& c) { return "Circle(r=" + std::to_string(c.radius) + ")"; },
            [](const Rectangle& r) {
                return "Rectangle(" + std::to_string(r.width) + "x" + std::to_string(r.height) + ")";
            },
            [](const Triangle& t) {
                return "Triangle(b=" + std::to_string(t.base) + ", h=" + std::to_string(t.height) + ")";
            },
        },
        shape
    );
}

// --- Example 2: Pure type-safe state machine with algebraic data types ---
struct Draft {
    int item_count;
};
struct Submitted {
    int item_count;
    double total;
};
struct Paid {
    std::string receipt_id;
};
struct Cancelled {
    std::string reason;
};

using OrderState = std::variant<Draft, Submitted, Paid, Cancelled>;

[[nodiscard]] OrderState submit_order(const OrderState& state, double unit_price) {
    return std::visit(
        overloaded{
            [unit_price](const Draft& d) -> OrderState {
                if (d.item_count <= 0) {
                    return Cancelled{"Cannot submit an empty order"};
                }
                return Submitted{d.item_count, d.item_count * unit_price};
            },
            [](const auto& other) -> OrderState { return other; }, // Already submitted/paid/cancelled
        },
        state
    );
}

[[nodiscard]] OrderState pay_order(const OrderState& state, std::string receipt) {
    return std::visit(
        overloaded{
            [&receipt](const Submitted&) -> OrderState { return Paid{std::move(receipt)}; },
            [](const auto& other) -> OrderState { return other; },
        },
        state
    );
}

[[nodiscard]] std::string status_label(const OrderState& state) {
    return std::visit(
        overloaded{
            [](const Draft& d) { return "Draft (" + std::to_string(d.item_count) + " items)"; },
            [](const Submitted& s) {
                return "Submitted (total $" + std::to_string(static_cast<int>(s.total)) + ")";
            },
            [](const Paid& p) { return "Paid (receipt " + p.receipt_id + ")"; },
            [](const Cancelled& c) { return "Cancelled: " + c.reason; },
        },
        state
    );
}

int main() {
    // 1. Exhaustive pattern matching over heterogeneous shapes without virtual dispatch
    const std::vector<Shape> shapes{
        Circle{2.0},
        Rectangle{4.0, 5.0},
        Triangle{6.0, 3.0},
    };

    double total_area = 0.0;
    for (const auto& shape : shapes) {
        const double a = area(shape);
        total_area += a;
        std::cout << describe(shape) << " -> area = " << a << '\n';
    }
    assert(std::abs(area(shapes[1]) - 20.0) < 1e-9);
    assert(std::abs(area(shapes[2]) - 9.0) < 1e-9);
    assert(total_area > 41.0);

    // 2. Pure state transitions (every step returns a new immutable OrderState)
    std::cout << "\nOrder lifecycle transitions:\n";
    const OrderState s0 = Draft{3};
    const OrderState s1 = submit_order(s0, 25.0);
    const OrderState s2 = pay_order(s1, "RCPT-42");

    std::cout << "  " << status_label(s0) << '\n';
    std::cout << "  " << status_label(s1) << '\n';
    std::cout << "  " << status_label(s2) << '\n';

    assert(std::holds_alternative<Paid>(s2));
    assert(std::get<Paid>(s2).receipt_id == "RCPT-42");

    // Attempting to submit an empty draft transitions cleanly to Cancelled
    const OrderState empty_cancelled = submit_order(Draft{0}, 25.0);
    std::cout << "  " << status_label(empty_cancelled) << '\n';
    assert(std::holds_alternative<Cancelled>(empty_cancelled));

    return 0;
}
