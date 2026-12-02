#include <rxcpp/rx.hpp>

#include <algorithm>
#include <cassert>
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::string normalize_word(std::string word) {
    constexpr std::string_view punctuation = ".,!?;:\"'()";
    while (!word.empty() && punctuation.find(word.front()) != std::string_view::npos) {
        word.erase(word.begin());
    }
    while (!word.empty() && punctuation.find(word.back()) != std::string_view::npos) {
        word.pop_back();
    }
    std::transform(word.begin(), word.end(), word.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return word;
}

std::vector<std::string> tokenize(const std::string& text) {
    std::istringstream iss(text);
    std::vector<std::string> tokens;
    std::string token;
    while (iss >> token) {
        tokens.push_back(std::move(token));
    }
    return tokens;
}

} // namespace

int main() {
    const std::string sample_text =
        "Functional C++ makes reactive streams clean. "
        "Reactive streams transform data with pure, composable functions in C++!";

    const auto tokens = tokenize(sample_text);
    std::map<std::string, int> final_counts;

    rxcpp::observable<>::iterate(tokens)
        .map(&normalize_word)
        .filter([](const std::string& word) { return !word.empty(); })
        .reduce(
            std::map<std::string, int>{},
            [](std::map<std::string, int> counts, const std::string& word) {
                ++counts[word];
                return counts;
            }
        )
        .subscribe(
            [&final_counts](const std::map<std::string, int>& counts) {
                final_counts = counts;
                std::cout << "Word frequencies:\n";
                for (const auto& [word, freq] : counts) {
                    std::cout << "  " << word << ": " << freq << '\n';
                }
            },
            [] { std::cout << "OnCompleted\n"; }
        );

    assert(final_counts.at("c++") == 2);
    assert(final_counts.at("reactive") == 2);
    assert(final_counts.at("streams") == 2);
    assert(final_counts.at("functional") == 1);

    return 0;
}
