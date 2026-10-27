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

This change establishes the repository layout and ignore rules. The repository does not yet contain `CMakeLists.txt`, application source code, or an automated test, so build, run, and test commands are not available yet.

The remaining Sprint 0 setup includes a shared CMake configuration, a runnable application, at least one passing automated test, documented build/run/test commands, and agreed coding conventions. Each team member must independently verify cloning, building, running, testing, and the branch/commit/push/PR workflow (Week 6.2, pages 5 and 31–34).

## Contribution workflow

Start an issue-specific branch from the latest `main`, commit and push the changes, and open a pull request for teammate review before merging. Link the relevant issue and describe validation in the PR. Keep merged branches as instructed in the Sprint 0 class session.

## Contributing
See [Coding Conventions](docs/CODING_CONVENTIONS.md) before opening a PR.
