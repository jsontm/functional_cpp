#include <functional>
#include <iostream>
#include <vector>

void demo_function() {
    std::cout << "Called free function demo_function\n";
}

void adder(int a, int b) {
    std::cout << "Called adder: " << a << " + " << b << " = " << (a + b) << '\n';
}

struct Functor {
    void operator()() const {
        std::cout << "Called Functor::operator()\n";
    }
};

struct Greeter {
    void greet(const char* name) const {
        std::cout << "Called member function Greeter::greet: Hello, " << name << "!\n";
    }
};

int main() {
    std::vector<std::function<void()>> funcs;

    // 1. Free function
    funcs.emplace_back(demo_function);

    // 2. Function object (functor)
    funcs.emplace_back(Functor{});

    // 3. Stateless lambda
    funcs.emplace_back([] { std::cout << "Called stateless lambda\n"; });

    // 4. Stateful capturing lambda
    int factor = 7;
    funcs.emplace_back([factor] {
        std::cout << "Called capturing lambda: 6 * " << factor << " = " << (6 * factor) << '\n';
    });

    // 5. Classic std::bind (C++11)
    funcs.emplace_back(std::bind(&adder, 10, 15));

    // 6. Modern std::bind_front (C++20)
    funcs.emplace_back(std::bind_front(&adder, 20, 22));

    // 7. Member function bound to an object instance via std::bind_front
    const Greeter greeter{};
    funcs.emplace_back(std::bind_front(&Greeter::greet, greeter, "Functional C++"));

    for (const auto& func : funcs) {
        func();
    }

    return 0;
}
