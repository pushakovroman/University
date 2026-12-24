cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(TransportLogisticsLab3 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable gcov code coverage flags" OFF)

if(MSVC)
    add_compile_options(/utf-8 /W4 /EHsc)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_COVERAGE)
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
    endif()
endif()

set(LOGISTICS_SOURCES
    src/LogisticsExceptions.cpp
    src/GeoAndRouting.cpp
    src/CargoAndCustoms.cpp
    src/FleetAndVehicles.cpp
    src/Warehousing.cpp
    src/StaffAndMaintenance.cpp
    src/CustomersAndOrders.cpp
    src/CustomerServiceAndComms.cpp
    src/FinanceAndInsurance.cpp
    src/AnalyticsAndCompany.cpp
)

add_library(logistics_lib STATIC ${LOGISTICS_SOURCES})
target_include_directories(logistics_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(logistics_app
    src/main.cpp
)
target_link_libraries(logistics_app PRIVATE logistics_lib)

find_path(UNITTESTPP_INCLUDE_DIR NAMES UnitTest++/UnitTest++.h)
find_library(UNITTESTPP_LIBRARY NAMES UnitTest++)

add_executable(logistics_tests
    tests/test_logistics.cpp
)

if(UNITTESTPP_INCLUDE_DIR AND UNITTESTPP_LIBRARY)
    target_include_directories(logistics_tests PRIVATE ${UNITTESTPP_INCLUDE_DIR})
    target_link_libraries(logistics_tests PRIVATE logistics_lib ${UNITTESTPP_LIBRARY})
else()
    target_include_directories(logistics_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    )
    target_link_libraries(logistics_tests PRIVATE logistics_lib)
endif()

enable_testing()
add_test(NAME LogisticsUnitTests COMMAND logistics_tests)
