cmake_minimum_required(VERSION 3.20)

project(EquipmentLendingSystem LANGUAGES CXX)

add_executable(equipment_lending src/main.cpp)

target_compile_features(equipment_lending PRIVATE cxx_std_17)

set_target_properties(equipment_lending PROPERTIES CXX_EXTENSIONS OFF)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()

    FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(equipment_lending_tests tests/test_setup.cpp)

    target_compile_features(equipment_lending_tests PRIVATE cxx_std_17)

    target_link_libraries(equipment_lending_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(equipment_lending_tests)

    add_test(NAME app_starts COMMAND equipment_lending)
endif()