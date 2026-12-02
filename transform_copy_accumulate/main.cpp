#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <vector>

int main() {
    const auto render = [](const auto& collection) {
        for (const auto& val : collection) {
            std::cout << val << ' ';
        }
        std::cout << '\n';
    };

    const std::vector<int> in_collection{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Classic STL map -> filter -> reduce (allocates intermediate vectors)
    std::vector<int> out_collection;
    out_collection.reserve(in_collection.size());
    std::transform(
        in_collection.begin(), in_collection.end(),
        std::back_inserter(out_collection),
        [](int value) { return value * 3; }
    );
    std::cout << "transform (x * 3):     ";
    render(out_collection);

    std::vector<int> filtered_collection;
    std::copy_if(
        out_collection.begin(), out_collection.end(),
        std::back_inserter(filtered_collection),
        [](int value) { return value % 2 != 0; }
    );
    std::cout << "copy_if (odd):         ";
    render(filtered_collection);

    const int classic_result = std::accumulate(
        filtered_collection.begin(), filtered_collection.end(),
        0, std::plus<>{}
    );
    std::cout << "accumulate (sum):      " << classic_result << '\n';

    // Modern C++20 Ranges equivalent: lazy pipeline with ZERO intermediate allocations
    auto pipeline = in_collection
        | std::views::transform([](int value) { return value * 3; })
        | std::views::filter([](int value) { return value % 2 != 0; });

    const int ranges_result = std::accumulate(pipeline.begin(), pipeline.end(), 0);
    std::cout << "C++20 ranges pipeline: " << ranges_result << '\n';

    // 3 * (1 + 3 + 5 + 7 + 9) = 3 * 25 = 75
    assert(classic_result == 75);
    assert(ranges_result == classic_result);

    return 0;
}
