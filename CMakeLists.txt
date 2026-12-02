cmake_minimum_required(VERSION 3.16)
project(LibraryCatalog LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Build with ASan and UBSan" OFF)
set(PROJECT_WARNINGS -Wall -Wextra -Wpedantic)

function(apply_warnings_and_sanitizers target)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE ${PROJECT_WARNINGS} -g)
        if(ENABLE_SANITIZERS)
            target_compile_options(${target} PRIVATE
                -fsanitize=address,undefined
                -fno-omit-frame-pointer -g
            )
            target_link_options(${target} PRIVATE
                -fsanitize=address,undefined
            )
        endif()
    endif()
endfunction()

# Бібліотека проєкту (включає заголовки шаблонів Catalog.h та Algorithms.h)
add_library(library_core STATIC
    src/book.cpp
    src/TagList.cpp
    src/Money.cpp
    src/library.cpp
    src/LibraryItem.cpp
    src/Periodical.cpp
    src/Newspaper.cpp
    src/printCard.cpp
    src/Reader.cpp
    src/Loan.cpp
    src/Catalog.h
    src/Algorithms.h
)
target_compile_features(library_core PUBLIC cxx_std_17)
target_include_directories(library_core PUBLIC src)
apply_warnings_and_sanitizers(library_core)

add_executable(book_demo src/main.cpp)
target_link_libraries(book_demo PRIVATE library_core)
apply_warnings_and_sanitizers(book_demo)

enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

foreach(test_target test_operators test_loan_reader test_hierarchy test_polymorphism)
    add_executable(${test_target} tests/${test_target}.cpp)
    target_link_libraries(${test_target} PRIVATE library_core GTest::gtest_main)
    apply_warnings_and_sanitizers(${test_target})
endforeach()

include(GoogleTest)
gtest_discover_tests(test_operators)
gtest_discover_tests(test_loan_reader)
gtest_discover_tests(test_hierarchy)
gtest_discover_tests(test_polymorphism)