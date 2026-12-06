# 1. Project basics: minimum CMake version, project name, and enabled language.
# 1. 工程基础：最低 CMake 版本、工程名称和使用的语言。
cmake_minimum_required(VERSION 3.20)
project(EquipmentLendingSystem LANGUAGES CXX)


# 2. Main application: build the equipment_lending executable from main.cpp.
# 2. 主程序：由 main.cpp 生成 equipment_lending 可执行程序。
add_executable(
    equipment_lending
    src/main.cpp
)

# Require at least C++17 for this target and disable compiler-specific extensions.
# 该目标至少使用 C++17，并关闭编译器特有的语言扩展模式。
target_compile_features(equipment_lending PRIVATE cxx_std_17)
set_target_properties(equipment_lending PROPERTIES CXX_EXTENSIONS OFF)

# 2.1 Shared library: discover src/*.cpp automatically, excluding main.cpp. The app and tests link the same library.
# 2.1 共享库：自动查找 src/ 下除 main.cpp 外的 .cpp 文件。主程序和测试链接同一个库。
file(GLOB lendingSources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM lendingSources "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
add_library(lending_core STATIC ${lendingSources})
target_include_directories(lending_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(lending_core PUBLIC cxx_std_17)
set_target_properties(lending_core PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(equipment_lending PRIVATE lending_core)


# 3. Testing option: CTest provides BUILD_TESTING, which defaults to ON.
# 3. 测试开关：CTest 提供 BUILD_TESTING，默认开启。
# Configure with -DBUILD_TESTING=OFF to skip the testing configuration below.
# 配置时使用 -DBUILD_TESTING=OFF，可跳过下面的测试相关配置。
include(CTest)

if(BUILD_TESTING)
    # 3.1 Obtain GoogleTest: load the module, declare the URL, and add the dependency.
    # 3.1 获取 GoogleTest：加载工具、登记下载地址，再接入工程。
    include(FetchContent)

    # When CMP0135 is supported, use extraction-time timestamps to aid rebuilds after updates.
    # 支持 CMP0135 时，采用解压时的时间戳，帮助依赖更新后重新构建。
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
    )
    FetchContent_MakeAvailable(googletest)

    # 3.2 Test executable: discover tests/*.cpp automatically and link the implementation from lending_core.
    # 3.2 测试程序：自动查找 tests/ 下的 .cpp 文件，并链接 lending_core 中的被测实现。
    file(GLOB testSources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
    add_executable(
        equipment_lending_tests
        ${testSources}
    )

    # Search include/ for project headers when compiling this test target.
    # 编译该测试目标时，到 include/ 中查找项目头文件。
    target_include_directories(
        equipment_lending_tests
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )
    target_compile_features(equipment_lending_tests PRIVATE cxx_std_17)

    # gtest_main supplies the test program's main() entry point and GoogleTest dependencies.
    # gtest_main 提供测试程序的 main() 入口及所需的 GoogleTest 依赖。
    target_link_libraries(equipment_lending_tests PRIVATE lending_core GTest::gtest_main)

    # 3.3 Register tests: discover TEST(...) cases after the build for execution by CTest.
    # 3.3 注册测试：构建后自动发现 TEST(...)，交给 CTest 执行。
    include(GoogleTest)
    gtest_discover_tests(equipment_lending_tests)

    # Also register an application startup check; exit code 0 means success by default.
    # 另行注册主程序启动检查：默认以退出码 0 判断通过。
    add_test(
        NAME app_starts
        COMMAND equipment_lending
    )

    # Run each search scenario through the application executable.
    # 使用主程序分别验证三个搜索场景。
    foreach(searchCase IN ITEMS matches no_matches empty_input)
        add_test(
            NAME app_search_${searchCase}
            COMMAND ${CMAKE_COMMAND}
                "-DAPP_EXECUTABLE=$<TARGET_FILE:equipment_lending>"
                "-DSEARCH_CASE=${searchCase}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/search_cli.cmake"
        )
    endforeach()

    add_test(
        NAME app_equipment_availability
        COMMAND ${CMAKE_COMMAND}
            "-DAPP_EXECUTABLE=$<TARGET_FILE:equipment_lending>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/availability_cli.cmake"
    )

    add_test(
        NAME app_borrower_registration
        COMMAND ${CMAKE_COMMAND}
            "-DAPP_EXECUTABLE=$<TARGET_FILE:equipment_lending>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/borrower_registration_cli.cmake"
    )

    add_test(
        NAME app_lending_flow
        COMMAND ${CMAKE_COMMAND}
            "-DAPP_EXECUTABLE=$<TARGET_FILE:equipment_lending>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/lending_flow_cli.cmake"
    )
endif()
