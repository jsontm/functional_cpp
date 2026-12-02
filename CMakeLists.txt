cmake_minimum_required(VERSION 3.16)

project(functional_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_CPP23_EXAMPLES "Build C++23 examples when supported by the compiler" ON)
option(BUILD_BOOST_EXAMPLES "Build Boost.Hana examples when Boost is installed" ON)
option(BUILD_RXCPP_EXAMPLES "Build RxCpp examples when RxCpp headers are available" ON)
option(FETCH_RXCPP "Automatically download RxCpp headers with FetchContent if not found locally" OFF)
set(RXCPP_INCLUDE_DIR "" CACHE PATH "Optional path to RxCpp src directory containing rxcpp/rx.hpp")

include(CTest)

function(add_functional_example target_name source_file)
    add_executable(${target_name} ${source_file})
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME ${target_name} COMMAND ${target_name})
endfunction()

# --- Standard C++20 examples (zero external dependencies) ---
set(CORE_EXAMPLES
    algebraic_data_types
    bind_ages
    concepts_and_constrained_lambdas
    demo_std_function
    function_composition
    functional_continuous_add
    immutability_and_pure_functions
    lambda_closures
    lambda_curry
    monadic_error_handling
    ranges_pipelines
    tmp_cubed
    tmp_factorial
    tmp_fib
    transform_copy_accumulate
)

foreach(example IN LISTS CORE_EXAMPLES)
    add_functional_example(${example} "${example}/main.cpp")
endforeach()

# --- Catch2 unit test example (uses bundled single-header Catch2 v2) ---
add_functional_example(catch2_fib "catch2_fib/main.cpp")
target_include_directories(catch2_fib SYSTEM PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/catch2_fib")

# --- Optional C++23 example ---
if(BUILD_CPP23_EXAMPLES)
    include(CheckCXXCompilerFlag)
    if(MSVC)
        check_cxx_compiler_flag("/std:c++latest" COMPILER_SUPPORTS_CXX23)
    else()
        check_cxx_compiler_flag("-std=c++23" COMPILER_SUPPORTS_CXX23)
    endif()

    if(COMPILER_SUPPORTS_CXX23)
        add_functional_example(cpp23_functional "cpp23_functional/main.cpp")
        target_compile_features(cpp23_functional PRIVATE cxx_std_23)
    else()
        message(STATUS "Skipping cpp23_functional: compiler does not support C++23")
    endif()
endif()

# --- Optional Boost.Hana example ---
if(BUILD_BOOST_EXAMPLES)
    find_package(Boost CONFIG QUIET)
    if(Boost_FOUND AND TARGET Boost::headers)
        add_functional_example(boost_hana_example "boost_hana_example/main.cpp")
        target_link_libraries(boost_hana_example PRIVATE Boost::headers)
        message(STATUS "Boost found (${Boost_VERSION}): building boost_hana_example")
    else()
        find_path(BOOST_HANA_INCLUDE_DIR NAMES boost/hana.hpp)
        if(BOOST_HANA_INCLUDE_DIR)
            add_functional_example(boost_hana_example "boost_hana_example/main.cpp")
            target_include_directories(boost_hana_example SYSTEM PRIVATE "${BOOST_HANA_INCLUDE_DIR}")
            message(STATUS "Boost.Hana headers found at ${BOOST_HANA_INCLUDE_DIR}: building boost_hana_example")
        else()
            message(STATUS "Boost not found: skipping boost_hana_example (install libboost-dev or Boost headers to enable)")
        endif()
    endif()
endif()

# --- Optional RxCpp examples ---
if(BUILD_RXCPP_EXAMPLES)
    set(RXCPP_FOUND_DIR "")
    if(RXCPP_INCLUDE_DIR AND EXISTS "${RXCPP_INCLUDE_DIR}/rxcpp/rx.hpp")
        set(RXCPP_FOUND_DIR "${RXCPP_INCLUDE_DIR}")
    else()
        find_path(SYSTEM_RXCPP_INCLUDE_DIR
            NAMES rxcpp/rx.hpp
            PATH_SUFFIXES Rx/v2/src
        )
        if(SYSTEM_RXCPP_INCLUDE_DIR)
            set(RXCPP_FOUND_DIR "${SYSTEM_RXCPP_INCLUDE_DIR}")
        endif()
    endif()

    if(NOT RXCPP_FOUND_DIR AND FETCH_RXCPP)
        include(FetchContent)
        FetchContent_Populate(
            rxcpp
            QUIET
            GIT_REPOSITORY https://github.com/ReactiveX/RxCpp.git
            GIT_TAG v4.1.1
            GIT_SHALLOW TRUE
        )
        set(RXCPP_FOUND_DIR "${rxcpp_SOURCE_DIR}/Rx/v2/src")

        # Upstream RxCpp v4.1.1 declares `const rxu::error_ptr ep;` while assigning to it
        # in `on_error_notification::operator=`, which GCC 15+ and Clang 19+ reject
        # (see ReactiveX/RxCpp#611 and #612). Patch the fetched header in place.
        set(RXCPP_NOTIFICATION_HPP "${RXCPP_FOUND_DIR}/rxcpp/rx-notification.hpp")
        if(EXISTS "${RXCPP_NOTIFICATION_HPP}")
            file(READ "${RXCPP_NOTIFICATION_HPP}" RXCPP_NOTIF_CONTENT)
            string(REPLACE
                "const rxu::error_ptr ep;"
                "rxu::error_ptr ep;"
                RXCPP_NOTIF_PATCHED
                "${RXCPP_NOTIF_CONTENT}"
            )
            if(NOT RXCPP_NOTIF_PATCHED STREQUAL RXCPP_NOTIF_CONTENT)
                file(WRITE "${RXCPP_NOTIFICATION_HPP}" "${RXCPP_NOTIF_PATCHED}")
            endif()
        endif()
    endif()

    if(RXCPP_FOUND_DIR)
        message(STATUS "RxCpp found at ${RXCPP_FOUND_DIR}: building rx_cpp_example and reactive_word_freq_counter")
        foreach(rx_example IN ITEMS rx_cpp_example reactive_word_freq_counter)
            add_functional_example(${rx_example} "${rx_example}/main.cpp")
            target_include_directories(${rx_example} SYSTEM PRIVATE "${RXCPP_FOUND_DIR}")
        endforeach()
    else()
        message(STATUS "RxCpp not found: skipping rx_cpp_example and reactive_word_freq_counter "
                       "(pass -DRXCPP_INCLUDE_DIR=/path/to/RxCpp/Rx/v2/src or -DFETCH_RXCPP=ON to enable)")
    endif()
endif()
