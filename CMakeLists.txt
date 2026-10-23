cmake_minimum_required(VERSION 3.20)

project(EquipmentLendingSystem LANGUAGES CXX)

add_executable(equipment_lending src/main.cpp)

target_compile_features(equipment_lending PRIVATE cxx_std_17)

set_target_properties(equipment_lending PROPERTIES CXX_EXTENSIONS OFF)

include(CTest)

if(BUILD_TESTING)
    add_test(NAME app_starts COMMAND equipment_lending)
endif()