# Functional Modern C++

A curated collection of small, self-contained examples demonstrating functional programming patterns, compile-time metaprogramming, reactive streams, and modern C++ (C++17 / C++20 / C++23) idioms.

## Table of Contents

- [Examples Overview](#examples-overview)
  - [Core Functional Building Blocks](#core-functional-building-blocks)
  - [Collections, Algorithms & Ranges](#collections-algorithms--ranges)
  - [Type-Level & Algebraic Functional Programming](#type-level--algebraic-functional-programming)
  - [Compile-Time & Template Metaprogramming](#compile-time--template-metaprogramming)
  - [Reactive Programming & Testing](#reactive-programming--testing)
- [Prerequisites](#prerequisites)
- [Building and Running](#building-and-running)
  - [With CMake (Recommended)](#with-cmake-recommended)
  - [Enabling Optional Libraries (Boost.Hana & RxCpp)](#enabling-optional-libraries-boosthana--rxcpp)
  - [Compiling a Single Example Manually](#compiling-a-single-example-manually)
- [Key Modern C++ Functional Idioms](#key-modern-c-functional-idioms)

---

## Examples Overview

All core examples require **no external dependencies** and build with any C++20-compliant compiler (plus an optional C++23 showcase). Each executable contains runtime `assert` and/or compile-time `static_assert` checks verified via CTest.

### Core Functional Building Blocks

| Example | Standard | Concepts Demonstrated |
| --- | --- | --- |
| [`lambda_closures`](lambda_closures/main.cpp) | C++20 | Closure factories, C++14 init-capture, independent captured state, `constexpr` lambdas |
| [`functional_continuous_add`](functional_continuous_add/main.cpp) | C++20 | Stateful higher-order closures (`mutable` lambdas) usable at both compile time and runtime |
| [`lambda_curry`](lambda_curry/main.cpp) | C++20 | Manual generic currying (`int`, `std::string`) and a reusable variadic `curry` combinator |
| [`bind_ages`](bind_ages/main.cpp) | C++20 | Progression from imperative loops to `std::bind`, `std::ranges::count_if` + lambdas, and `std::bind_front` |
| [`demo_std_function`](demo_std_function/main.cpp) | C++20 | Type-erased callables in `std::function`: free functions, functors, lambdas, `std::bind`, `std::bind_front`, and member functions |
| [`function_composition`](function_composition/main.cpp) | C++20 | Higher-order combinators: variadic `compose` ($f \circ g$), left-to-right `pipe`, `flip`, and per-instance `memoize` |

### Collections, Algorithms & Ranges

| Example | Standard | Concepts Demonstrated |
| --- | --- | --- |
| [`transform_copy_accumulate`](transform_copy_accumulate/main.cpp) | C++20 | Classic STL map/filter/reduce (`std::transform`, `std::copy_if`, `std::accumulate`) compared against zero-allocation C++20 Ranges views |
| [`ranges_pipelines`](ranges_pipelines/main.cpp) | C++20 | Lazy infinite sequences (`std::views::iota`), composable view pipelines (`filter`, `transform`, `take`, `drop`, `reverse`, `join`), and range projections |
| [`immutability_and_pure_functions`](immutability_and_pure_functions/main.cpp) | C++20 | Value semantics, immutable "wither" updates, pure Elm/Redux-style state reducers via `std::accumulate`, `std::inclusive_scan`, and functional histograms |

### Type-Level & Algebraic Functional Programming

| Example | Standard | Concepts Demonstrated |
| --- | --- | --- |
| [`algebraic_data_types`](algebraic_data_types/main.cpp) | C++20 | Sum types (`std::variant`), exhaustive pattern matching with the `overloaded` visitor pattern (`std::visit`), and pure state-machine transitions |
| [`monadic_error_handling`](monadic_error_handling/main.cpp) | C++20 | Railway-oriented error handling without exceptions using a C++20 `Result<T, E>` (Either monad with `transform`, `and_then`, `or_else`) and `std::optional` combinators |
| [`concepts_and_constrained_lambdas`](concepts_and_constrained_lambdas/main.cpp) | C++20 | C++20 `concept` constraints, templated lambdas, C++17/20 variadic fold expressions, and standard-library heterogeneous `std::tuple` dispatch |
| [`cpp23_functional`](cpp23_functional/main.cpp) | C++23 | Native `std::optional` monadic methods (`.and_then`, `.transform`, `.or_else`), `std::ranges::fold_left`, `std::views::zip`/`zip_transform`, and `std::expected` |

### Compile-Time & Template Metaprogramming

| Example | Standard | Dependencies | Concepts Demonstrated |
| --- | --- | --- | --- |
| [`tmp_cubed`](tmp_cubed/main.cpp) | C++20 | None | Constrained `constexpr` generics vs classic TMP (`static constexpr`, `_v` variable templates) vs C++20 `consteval` |
| [`tmp_factorial`](tmp_factorial/main.cpp) | C++20 | None | Tail-recursive `constexpr` factorial vs template specialization TMP (handling `0! = 1` and 64-bit values up to `20!`) vs `consteval` |
| [`tmp_fib`](tmp_fib/main.cpp) | C++20 | None | Compile-time Fibonacci via template specialization (`std::uint64_t`, up to `fib(93)`) compared with `O(N)` C++20 `consteval` |
| [`boost_hana_example`](boost_hana_example/main.cpp) | C++20 | Boost.Hana | Heterogeneous tuple filtering (`hana::filter`, `hana::is_valid`, `hana::compose`) at compile time |

### Reactive Programming & Testing

| Example | Standard | Dependencies | Concepts Demonstrated |
| --- | --- | --- | --- |
| [`rx_cpp_example`](rx_cpp_example/main.cpp) | C++20 | RxCpp | Reactive streams with `rxcpp::observable<>::iterate`, `.filter()`, `.count()`, and `.subscribe()` |
| [`reactive_word_freq_counter`](reactive_word_freq_counter/main.cpp) | C++20 | RxCpp | End-to-end reactive text pipeline (`map` -> `filter` -> `reduce`) computing word frequencies |
| [`catch2_fib`](catch2_fib/main.cpp) | C++20 | Bundled Catch2 v2 | Unit testing a pure, `O(n)` tail-recursive `constexpr` Fibonacci function with runtime `REQUIRE` and compile-time `STATIC_REQUIRE` |

---

## Prerequisites

- **Compiler**: GCC 11+, Clang 14+, or MSVC 19.29+ (GCC 13+ / Clang 18+ recommended for `cpp23_functional`)
- **Build tool**: CMake 3.16+ (optional — every standalone example can also be compiled directly with a single compiler invocation)
- **Optional third-party libraries** (automatically skipped by CMake if not present):
  - **Boost** (`libboost-dev` on Debian/Ubuntu, `brew install boost` on macOS) for `boost_hana_example`
  - **RxCpp** (header-only; install locally or pass `-DFETCH_RXCPP=ON` to CMake) for `rx_cpp_example` and `reactive_word_freq_counter`

---

## Building and Running

### With CMake (Recommended)

Configure, build all available examples, and execute the full test suite with CTest:

```bash
cmake -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run any individual example directly from the build directory:

```bash
./build/ranges_pipelines
./build/algebraic_data_types
./build/catch2_fib --success
```

### Enabling Optional Libraries (Boost.Hana & RxCpp)

- **Boost.Hana**: CMake automatically detects Boost via `find_package(Boost)` and builds `boost_hana_example` when installed:
  ```bash
  # Ubuntu / Debian
  sudo apt-get install libboost-dev

  # macOS
  brew install boost
  ```
- **RxCpp**: Either point CMake at a local checkout of [ReactiveX/RxCpp](https://github.com/ReactiveX/RxCpp) or let CMake fetch the headers automatically via `FetchContent`:
  ```bash
  # Option 1: use a local RxCpp checkout
  cmake -B build -DRXCPP_INCLUDE_DIR=/path/to/RxCpp/Rx/v2/src

  # Option 2: download RxCpp headers automatically (includes a GCC 15+ / Clang 19+ header fix)
  cmake -B build -DFETCH_RXCPP=ON
  ```
- Optional build toggles:
  - `-DBUILD_CPP23_EXAMPLES=OFF` — skip the C++23 target
  - `-DBUILD_BOOST_EXAMPLES=OFF` — skip Boost.Hana even if Boost is installed
  - `-DBUILD_RXCPP_EXAMPLES=OFF` — skip RxCpp examples

### Compiling a Single Example Manually

Any zero-dependency C++20 example can be compiled in one command:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic ranges_pipelines/main.cpp -o ranges_pipelines && ./ranges_pipelines
```

For the C++23 example:

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic cpp23_functional/main.cpp -o cpp23_functional && ./cpp23_functional
```

For `boost_hana_example` (with Boost headers on your include path):

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic boost_hana_example/main.cpp -o boost_hana_example && ./boost_hana_example
```

For an RxCpp example:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -isystem /path/to/RxCpp/Rx/v2/src reactive_word_freq_counter/main.cpp -o reactive_word_freq_counter && ./reactive_word_freq_counter
```

---

## Key Modern C++ Functional Idioms

- **Prefer lambdas & `std::bind_front` over `std::bind`**: Lambdas are easier to read, inline better, and preserve overload sets; `std::bind_front` (C++20) handles clean partial application without placeholders.
- **Prefer C++20 Ranges (`std::views::*`) over multi-pass intermediate containers**: Pipelines like `xs | views::transform(...) | views::filter(...)` are lazy and avoid unnecessary heap allocations.
- **Prefer `constexpr` / `consteval` over classic TMP `enum` hacks**: Compile-time functions are readable, debuggable, avoid C++20 `-Wdeprecated-enum-enum-conversion` warnings, and compose naturally with `static_assert`.
- **Model domains with Algebraic Data Types (`std::variant` + `std::visit`)**: Combining sum types with the `overloaded` visitor enforces exhaustive handling of every case at compile time without inheritance hierarchies or virtual dispatch.
- **Compose fallible operations monadically (`std::optional` / `Result` / C++23 `std::expected`)**: `and_then`, `transform`, and `or_else` turn deeply nested error checks into linear, readable pipelines.
- **Replace SFINAE boilerplate with C++20 `concept`s and fold expressions**: Expressive type constraints and pack reductions make generic functional code concise and produce clear diagnostics.
