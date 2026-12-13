cmake_minimum_required(VERSION 3.16)
project(delivery LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(DELIVERY_BUILD_TESTS "Build GoogleTest tests" ON)
option(DELIVERY_BUILD_GUI "Build the Qt interface when available" ON)
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(delivery_core STATIC
    src/order.cpp src/person.cpp src/courier.cpp src/delivery_service.cpp
    src/first_free_distributor.cpp src/heavy_first_distributor.cpp
    src/distributor_creator.cpp src/storage.cpp src/menu.cpp)
target_include_directories(delivery_core PUBLIC include)

add_executable(delivery src/main.cpp)
target_link_libraries(delivery PRIVATE delivery_core)

if(DELIVERY_BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Widgets)
    if(Qt6_FOUND)
        add_library(delivery_window STATIC gui/main_window.cpp gui/main_window.h)
        set_target_properties(delivery_window PROPERTIES AUTOMOC ON)
        target_include_directories(delivery_window PUBLIC gui)
        target_link_libraries(delivery_window PUBLIC delivery_core Qt6::Widgets)
        add_executable(delivery_gui gui/main.cpp)
        target_link_libraries(delivery_gui PRIVATE delivery_window)
    else()
        message(STATUS "Qt 6 Widgets not found. Skipping GUI and its test.")
    endif()
endif()

if(DELIVERY_BUILD_TESTS)
    enable_testing()
    find_package(GTest CONFIG QUIET)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0 GIT_SHALLOW TRUE)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()
    add_executable(delivery_tests tests/test_delivery.cpp tests/test_regression.cpp)
    target_link_libraries(delivery_tests PRIVATE delivery_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(delivery_tests)
    if(TARGET delivery_window)
        add_executable(delivery_gui_test tests/test_gui.cpp)
        target_link_libraries(delivery_gui_test PRIVATE delivery_window GTest::gtest)
        gtest_add_tests(TARGET delivery_gui_test TEST_LIST gui_tests)
        set_tests_properties(${gui_tests} PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 20)
    endif()
endif()
