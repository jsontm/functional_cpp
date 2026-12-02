#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <variant>
#include <vector>

// --- 1. Immutable value objects with pure "wither" transformations ---
struct UserProfile {
    std::string username;
    int level;
    bool active;

    [[nodiscard]] UserProfile with_level(int new_level) const {
        return UserProfile{username, new_level, active};
    }

    [[nodiscard]] UserProfile with_active(bool new_active) const {
        return UserProfile{username, level, new_active};
    }
};

// --- 2. Pure Elm/Redux-style state reducer folded over an action log ---
struct AppState {
    int counter = 0;
    int total_actions = 0;
};

struct Increment { int delta; };
struct Decrement { int delta; };
struct Reset {};

using Action = std::variant<Increment, Decrement, Reset>;

[[nodiscard]] AppState reduce(const AppState& state, const Action& action) {
    if (const auto* inc = std::get_if<Increment>(&action)) {
        return AppState{state.counter + inc->delta, state.total_actions + 1};
    }
    if (const auto* dec = std::get_if<Decrement>(&action)) {
        return AppState{state.counter - dec->delta, state.total_actions + 1};
    }
    return AppState{0, state.total_actions + 1};
}

// --- 3. Pure functional fold building a histogram without an external mutable loop ---
[[nodiscard]] std::map<std::size_t, int> word_length_histogram(const std::vector<std::string>& words) {
    return std::accumulate(
        words.begin(), words.end(),
        std::map<std::size_t, int>{},
        [](std::map<std::size_t, int> acc, const std::string& word) {
            ++acc[word.size()];
            return acc;
        }
    );
}

int main() {
    // 1. Original profile is never mutated; transformations return new values
    const UserProfile v1{"ada", 1, true};
    const UserProfile v2 = v1.with_level(5).with_active(false);

    std::cout << "v1: " << v1.username << " level=" << v1.level << " active=" << v1.active << '\n';
    std::cout << "v2: " << v2.username << " level=" << v2.level << " active=" << v2.active << '\n';
    assert(v1.level == 1 && v1.active);
    assert(v2.level == 5 && !v2.active);

    // 2. Folding an immutable action log through a pure reducer
    const std::vector<Action> actions{
        Increment{10},
        Increment{5},
        Decrement{3},
        Reset{},
        Increment{42},
    };

    const AppState final_state = std::accumulate(actions.begin(), actions.end(), AppState{}, reduce);
    std::cout << "\nFinal reduced state: counter=" << final_state.counter
              << ", total_actions=" << final_state.total_actions << '\n';
    assert(final_state.counter == 42);
    assert(final_state.total_actions == 5);

    // 3. Running totals via std::inclusive_scan (functional prefix sum)
    const std::vector<int> daily_deltas{10, -2, 5, 8, -1};
    std::vector<int> running_balance(daily_deltas.size());
    std::inclusive_scan(daily_deltas.begin(), daily_deltas.end(), running_balance.begin());

    std::cout << "\nRunning balance (inclusive_scan): ";
    for (int balance : running_balance) {
        std::cout << balance << ' ';
    }
    std::cout << '\n';
    assert((running_balance == std::vector<int>{10, 8, 13, 21, 20}));

    // 4. Functional fold to produce a word-length histogram
    const std::vector<std::string> words{"pure", "modern", "cpp", "fold", "map", "value"};
    const auto hist = word_length_histogram(words);
    std::cout << "\nWord length histogram:\n";
    for (const auto& [len, count] : hist) {
        std::cout << "  length " << len << ": " << count << '\n';
    }
    assert(hist.at(3) == 2); // cpp, map
    assert(hist.at(4) == 2); // pure, fold
    assert(hist.at(5) == 1); // value
    assert(hist.at(6) == 1); // modern

    return 0;
}
