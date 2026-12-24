cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(Lab4Variant7 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable code coverage flags for GCC/Clang" OFF)

if(MSVC)
    add_compile_options(/utf-8 /W4 /permissive-)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_COVERAGE)
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
    endif()
endif()

add_library(lab4_lib STATIC
    src/Product.cpp
    src/GraphExceptions.cpp
)

target_include_directories(lab4_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(lab4_app
    src/main.cpp
)
target_link_libraries(lab4_app PRIVATE lab4_lib)

find_path(UNITTESTPP_INCLUDE_DIR NAMES UnitTest++/UnitTest++.h)
find_library(UNITTESTPP_LIBRARY NAMES UnitTest++)

add_executable(lab4_tests
    tests/test_lab4.cpp
)

if(UNITTESTPP_INCLUDE_DIR AND UNITTESTPP_LIBRARY)
    target_include_directories(lab4_tests PRIVATE ${UNITTESTPP_INCLUDE_DIR})
    target_link_libraries(lab4_tests PRIVATE lab4_lib ${UNITTESTPP_LIBRARY})
else()
    target_include_directories(lab4_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    )
    target_link_libraries(lab4_tests PRIVATE lab4_lib)
endif()

enable_testing()
add_test(NAME Lab4UnitTests COMMAND lab4_tests)
