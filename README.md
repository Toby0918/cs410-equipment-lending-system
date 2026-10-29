# cs410-equipment-lending-system
CS410 Fall 2026 — Project 5: University Equipment Lending System.

1. Project goal statement:
  The University Equipment Lending System will help track equipment by adding new equipment, keeping track of who borrowed it, when it is due, and its availability, so that equipment can be returned to the university when appropriate.

## Repository structure

| Path | Purpose |
| --- | --- |
| `include/` | C++ headers and public interfaces. |
| `src/` | C++ implementations and the application entry point. |
| `tests/` | Automated test source files. |
| `docs/` | Requirements, architecture diagrams, design notes, and team documentation. |

The layout follows the CS410 Week 6.2 Sprint 0 slides, pages 6–8. Each directory contains a `.gitkeep` placeholder so Git preserves the initial empty structure. Remove a placeholder when that directory contains project files.

## Sprint 0 status

The repository now contains a minimal C++ application, a CMake configuration, and one automated startup test registered with CTest.

The application prints `University Equipment Lending System` and exits successfully. The `app_starts` test checks that the application runs and returns exit code 0. It does not check the printed text or any equipment-lending business rules.

Business features, business-rule tests, and team coding conventions still need further work. Each team member must independently complete the Sprint 0 self-check.

## Build, run, and test on Windows

Required tools are CMake 3.20 or newer, a compiler supporting C++17, and Ninja. The commands below assume that `cmake`, `ctest`, `ninja`, and the compiler are available in the current terminal's PATH. When using tools bundled with an IDE, configure the terminal environment or use their full executable paths.

Run these commands in PowerShell from the repository root:

```powershell
$cs410BuildDir = Join-Path $env:TEMP "cs410-equipment-lending-sprint0-build"
cmake -S . -B "$cs410BuildDir" -G Ninja -DBUILD_TESTING=ON
cmake --build "$cs410BuildDir"
& "$cs410BuildDir\equipment_lending.exe"
ctest --test-dir "$cs410BuildDir" --output-on-failure --no-tests=error
```

The application should print:

```text
University Equipment Lending System
```

CTest should report one passing test. Build files are stored in the temporary directory, outside the source repository.

## Contribution workflow

Start an issue-specific branch from the latest `main`, commit and push the changes, and open a pull request for teammate review before merging. Link the relevant issue and describe validation in the PR. Keep merged branches as instructed in the Sprint 0 class session.

## Contributing
See [Coding Conventions](docs/CODING_CONVENTIONS.md) before opening a PR.
