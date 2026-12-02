#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

struct Product {
    std::string name;
    std::string category;
    double price;
};

int main() {
    // 1. Lazy infinite sequence: std::views::iota(1) produces 1, 2, 3, ... on demand.
    // Putting `take(5)` before `transform` ensures only the 5 needed elements are transformed.
    int filter_evals = 0;
    int transform_evals = 0;
    auto first_five_even_squares = std::views::iota(1)
        | std::views::filter([&filter_evals](int n) {
              ++filter_evals;
              return n % 2 == 0;
          })
        | std::views::take(5)
        | std::views::transform([&transform_evals](int n) {
              ++transform_evals;
              return n * n;
          });

    std::vector<int> results;
    for (int val : first_five_even_squares) {
        results.push_back(val);
    }

    std::cout << "First 5 even squares (filtered " << filter_evals
              << " inputs, transformed " << transform_evals << "): ";
    for (int val : results) {
        std::cout << val << ' ';
    }
    std::cout << '\n';

    assert((results == std::vector<int>{4, 16, 36, 64, 100}));
    assert(transform_evals == 5);
    assert(filter_evals <= 12); // Lazily inspected only the start of the infinite sequence

    // 2. Flattening nested data with std::views::join + reverse + drop
    const std::vector<std::vector<int>> nested{{1, 2}, {3, 4, 5}, {6}};
    auto flattened_reversed = nested
        | std::views::join
        | std::views::reverse
        | std::views::drop(1); // Skip 6 -> 5, 4, 3, 2, 1

    std::vector<int> flat_vec;
    for (int v : flattened_reversed) {
        flat_vec.push_back(v);
    }
    std::cout << "Flattened, reversed, drop(1): ";
    for (int v : flat_vec) {
        std::cout << v << ' ';
    }
    std::cout << '\n';
    assert((flat_vec == std::vector<int>{5, 4, 3, 2, 1}));

    // 3. C++20 Range algorithms with projections (member pointers as pure accessors)
    std::vector<Product> catalog{
        {"Keyboard", "Hardware", 129.0},
        {"Clean C++", "Book", 45.0},
        {"Monitor", "Hardware", 349.0},
        {"Functional C++", "Book", 52.0},
        {"Mouse", "Hardware", 59.0},
    };

    // Sort by price ascending using a projection instead of a verbose comparator lambda
    std::ranges::sort(catalog, std::ranges::less{}, &Product::price);

    const auto book_count = std::ranges::count(catalog, "Book", &Product::category);
    std::cout << "\nBooks in catalog: " << book_count << '\n';
    assert(book_count == 2);

    // Filter + transform pipeline over structs
    auto affordable_hardware = catalog
        | std::views::filter([](const Product& p) { return p.category == "Hardware" && p.price < 200.0; })
        | std::views::transform(&Product::name);

    std::cout << "Affordable hardware (< $200): ";
    std::vector<std::string> affordable_names;
    for (const auto& name : affordable_hardware) {
        affordable_names.push_back(name);
        std::cout << name << ' ';
    }
    std::cout << '\n';
    assert((affordable_names == std::vector<std::string>{"Mouse", "Keyboard"}));

    // Sum all prices lazily
    auto prices = catalog | std::views::transform(&Product::price);
    const double total = std::accumulate(prices.begin(), prices.end(), 0.0);
    std::cout << "Total catalog value: $" << total << '\n';
    assert(total == 634.0);

    return 0;
}
