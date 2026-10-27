# Coding Conventions

Proposed for team agreement (closes #30). Based on the style already used in src/main.cpp.

## Language and build
- C++17 (proposed; CMakeLists.txt does not set a standard yet, so we should add `set(CMAKE_CXX_STANDARD 17)`).
- Built with CMake (see README for exact commands).
- Code should compile without warnings.

## Files and folders
- Headers in include/, sources in src/, tests in tests/, design docs in docs/.
- One class per header/source pair, named after the class: Equipment.h / Equipment.cpp.
- Use `#pragma once` in every header.

## Naming
- Classes and enums: PascalCase (Equipment, LendingService, EquipmentStatus).
- Enum values: PascalCase (Available, UnderMaintenance).
- Functions and variables: camelCase (findByAssetTag, dueDate).
- Private members: trailing underscore (status_, assetTag_).
- Constants: kPascalCase (kMaxActiveLoans).

## Formatting
- 4-space indentation, no tabs.
- Opening braces on their own line (functions, classes, if/for/while).
- Always use braces, even for one-line if/else bodies.

## Practices
- Write `std::` explicitly; no `using namespace std;` (never in headers).
- Mark getters and other non-modifying methods `const`.
- Pass non-trivial objects by const reference.
- Failed operations throw std::runtime_error with a clear message
  (matches the Loan proposal in our Milestone 2 design).

## Tests
- Every new public behavior gets at least one test in tests/.
- Build and run all tests before opening a PR.
EOF
