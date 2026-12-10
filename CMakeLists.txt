cmake_minimum_required(VERSION 3.20)
project(oop_lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Debug | Release | RelWithDebInfo" FORCE)
endif()

option(ENABLE_SANITIZERS OFF)

function(oop_flags target)
    target_include_directories(${target} PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/include/models
            ${CMAKE_CURRENT_SOURCE_DIR}/include/tables
            ${CMAKE_CURRENT_SOURCE_DIR}/include/search
            ${CMAKE_CURRENT_SOURCE_DIR}/include/services
            ${CMAKE_CURRENT_SOURCE_DIR}/include/factory
            ${CMAKE_CURRENT_SOURCE_DIR}/include/menu)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -g)
    if(ENABLE_SANITIZERS)
        target_compile_options(${target} PRIVATE -fsanitize=address,undefined)
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    endif()
endfunction()

include(FetchContent)
FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()
include(GoogleTest)

add_library(shop_models STATIC
        src/models/product.cpp     include/models/product.h
        src/models/customer.cpp    include/models/customer.h
        src/models/category.cpp    include/models/category.h
        src/models/order.cpp       include/models/order.h)
oop_flags(shop_models)

add_library(shop_tables STATIC
        src/tables/product_table.cpp   include/tables/product_table.h
        src/tables/customer_table.cpp  include/tables/customer_table.h
        src/tables/order_table.cpp     include/tables/order_table.h)
target_link_libraries(shop_tables PUBLIC shop_models)
oop_flags(shop_tables)

add_library(shop_search STATIC
        src/search/search.cpp      include/search/search.h)
target_link_libraries(shop_search PUBLIC shop_models)
oop_flags(shop_search)
.
add_library(shop_services STATIC
        src/services/query.cpp     include/services/query.h
        src/services/commands.cpp  include/services/commands.h)
target_link_libraries(shop_services PUBLIC shop_tables shop_search)
oop_flags(shop_services)

add_library(shop_factory STATIC
        src/factory/factory.cpp    include/factory/factory.h)
target_link_libraries(shop_factory PUBLIC shop_models shop_search)
oop_flags(shop_factory)

add_library(shop_menu STATIC
        src/menu/menu.cpp include/menu/menu.h)
target_link_libraries(shop_menu PUBLIC shop_services shop_factory shop_tables)
oop_flags(shop_menu)

add_executable(oop_lab6 src/main.cpp)
target_link_libraries(oop_lab6 PRIVATE shop_menu)
oop_flags(oop_lab6)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/tests.cpp)
    add_executable(oop_lab6_tests tests/tests.cpp)
    target_link_libraries(oop_lab6_tests PRIVATE shop_menu GTest::gtest_main)
    oop_flags(oop_lab6_tests)
    gtest_discover_tests(oop_lab6_tests)
endif()
