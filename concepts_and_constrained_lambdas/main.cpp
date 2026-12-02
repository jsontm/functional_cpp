#include <cassert>
#include <concepts>
#include <iostream>
#include <numeric>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// 1. C++20 Concepts: declarative compile-time constraints replacing SFINAE / enable_if
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Concept checking for a member (compare with boost_hana_example's `hana::is_valid`)
template <typename T>
concept HasBedLength = requires(const T& v) {
    { v.bed_length } -> std::convertible_to<double>;
};

struct Truck {
    std::string name;
    double bed_length;
};

struct Car {
    std::string name;
};

struct Motorcycle {
    std::string name;
};

static_assert(HasBedLength<Truck>);
static_assert(!HasBedLength<Car>);
static_assert(!HasBedLength<Motorcycle>);

// 2. C++17/20 Variadic Fold Expressions: functional reductions over parameter packs
template <Numeric... Args>
constexpr auto sum_all(Args... args) noexcept {
    return (args + ... + 0);
}

template <typename Pred, typename... Args>
constexpr bool all_match(Pred pred, const Args&... args) {
    return (pred(args) && ...);
}

template <typename Fn, typename... Args>
constexpr void for_each_arg(Fn&& fn, Args&&... args) {
    (fn(std::forward<Args>(args)), ...);
}

// 3. Compile-time heterogeneous tuple filtering using ONLY the C++20 standard library
template <typename Tuple, typename TruckFn, typename NonTruckFn>
void dispatch_vehicles(const Tuple& vehicles, TruckFn&& on_truck, NonTruckFn&& on_non_truck) {
    std::apply(
        [&](const auto&... vehicle) {
            auto visit_one = [&](const auto& v) {
                if constexpr (HasBedLength<std::remove_cvref_t<decltype(v)>>) {
                    on_truck(v);
                } else {
                    on_non_truck(v);
                }
            };
            (visit_one(vehicle), ...);
        },
        vehicles
    );
}

static_assert(sum_all(1, 2, 3, 4, 5) == 15);
static_assert(all_match([](int x) { return x > 0; }, 1, 5, 42));
static_assert(!all_match([](int x) { return x > 0; }, 1, -3, 42));

int main() {
    // C++20 templated & constrained generic lambda
    const auto mean = []<Numeric T>(const std::vector<T>& xs) -> double {
        assert(!xs.empty());
        const double total = std::accumulate(xs.begin(), xs.end(), 0.0);
        return total / static_cast<double>(xs.size());
    };

    const std::vector<int> ints{10, 20, 30, 40};
    const std::vector<double> doubles{1.5, 2.5, 3.5};
    std::cout << "mean(ints)    = " << mean(ints) << '\n';
    std::cout << "mean(doubles) = " << mean(doubles) << '\n';
    assert(mean(ints) == 25.0);
    assert(mean(doubles) == 2.5);

    // Fold expressions at runtime
    std::cout << "sum_all(1, 2, 3.5, 4) = " << sum_all(1, 2, 3.5, 4) << '\n';
    assert(sum_all(1, 2, 3.5, 4) == 10.5);

    std::cout << "for_each_arg: ";
    for_each_arg([](const auto& item) { std::cout << '[' << item << "] "; }, 42, "C++20", 3.14);
    std::cout << '\n';

    // Standard-library C++20 heterogeneous tuple dispatch (zero external libraries!)
    const auto vehicles = std::make_tuple(
        Truck{"F-150", 8.5},
        Car{"Volt"},
        Motorcycle{"Ninja"}
    );

    int truck_count = 0;
    int non_truck_count = 0;
    std::cout << "\nHeterogeneous std::tuple dispatch via C++20 concepts:\n";
    dispatch_vehicles(
        vehicles,
        [&](const auto& t) {
            ++truck_count;
            std::cout << "  Truck     = " << t.name << ", bed length = " << t.bed_length << '\n';
        },
        [&](const auto& v) {
            ++non_truck_count;
            std::cout << "  Non-truck = " << v.name << '\n';
        }
    );

    assert(truck_count == 1);
    assert(non_truck_count == 2);

    return 0;
}
