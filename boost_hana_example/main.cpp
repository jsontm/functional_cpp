// Loki
// Boost.MPL
// Boost.Fusion
// Boost.Hana
// Boost.HOF

#include <boost/hana.hpp>
#include <cassert>
#include <iostream>
#include <string>

namespace hana = boost::hana;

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

int main() {
    const auto vehicles = hana::make_tuple(
        Truck{"F-150", 8.5},
        Car{"Volt"},
        Motorcycle{"Ninja"}
    );

    // Compile-time SFINAE predicate checking whether a type has a `bed_length` member
    constexpr auto has_bed_length = hana::is_valid(
        [](auto&& x) -> decltype((void)x.bed_length) {}
    );

    const auto trucks = hana::filter(vehicles, has_bed_length);
    const auto non_trucks = hana::filter(vehicles, hana::compose(hana::not_, has_bed_length));

    static_assert(hana::length(trucks) == hana::size_c<1>);
    static_assert(hana::length(non_trucks) == hana::size_c<2>);

    hana::for_each(trucks, [](const auto& vehicle) {
        std::cout << "Truck = " << vehicle.name
                  << ", bed length = " << vehicle.bed_length << '\n';
    });
    hana::for_each(non_trucks, [](const auto& vehicle) {
        std::cout << "Non-truck = " << vehicle.name << '\n';
    });

    return 0;
}
