# Project 5 Final Engineering Release Draft

**University Equipment Lending System · CS410 Fall 2026 · Status as of December 6, 2026**

| Build | Verified behavior | Evidence |
| --- | --- | --- |
| `main` at `6a750ec` | The staff CLI connects borrower registration, inventory, checkout, returns, and overdue reporting. All 101 CTest tests passed on Windows and Ubuntu. | [Merged commit][commit] · [Main Ubuntu CI 101/101][ci] |
| PR #50 at `5956f41` | Inferno verified checkout and returns manually and approved the integration. | [Merged PR #50][integration-pr] |

The integrated build is the baseline for rehearsal and release review. Record the release tag and package once the team completes review.

Milestone 5 is due **December 8**. The final package includes source, automated tests, build and CI configuration, requirements, updated architecture and design, documentation, install and run instructions, release notes, known issues, and technical debt. Fletcher announced final demos on **December 8 or 10**. Each team books one slot and prepares 3–4 slides and a live demo. Everyone should participate, with ten minutes total including questions. The team's slot and the Canvas submission entry are pending confirmation. [CS410 syllabus, p. 9][syllabus] · [Demo announcement][demo-announcement] · [Team schedule][release-checklist]

## Source, requirements, and architecture

| Deliverable | Baseline evidence |
| --- | --- |
| Source and automated tests | [Public headers][include] · [C++ source][src] · [Unit and CLI tests][tests] |
| Build, CI, and usage | [CMakeLists.txt][cmake] · [GitHub Actions workflow][workflow] · [README][readme] |
| Requirements | *FS2026_CS410_Projects.pdf*, PDF p. 8 (printed p. 7) · [Tracked requirements and acceptance criteria][issues] · [M1 product backlog][backlog] · [M2 design, §6 requirement mapping][architecture] |
| Architecture and design | [M2 design and UML][architecture] · [Submitted M2 design PDF][design-pdf] · M5 baseline update below |

### M5 architecture baseline

- CMake builds the C++17 `lending_core` library, which the CLI and GoogleTest executable both link. CTest registers unit tests and CLI checks for startup, search, availability, borrower registration, and the full lending flow. [Build configuration][cmake] · [CLI scenario test][flow-tests]
- The CLI seeds four sample items in a shared `EquipmentInventory` and passes that inventory and a session-local `BorrowerRegistry` to `LendingService`. Search reads the same inventory as checkout and availability. The service checks borrower eligibility against active and overdue loans, creates due dates from the equipment type, and updates the live item and its loan history. An overdue checkout rejection identifies the overdue loan. [Application entry point][main] · [Inventory][inventory] · [Lending service][lending-service]
- A `Loan` stores asset and borrower IDs, checkout and due dates, and an optional `ReturnRecord`. An open loan becomes overdue after its due date. A return requires the original asset tag and loan ID. The return operation records the condition and updates the equipment and loan together. [Loan implementation][loan] · [PR #41][return-pr] · [PR #50][integration-pr]
- The M2 design and UML describe the planned boundaries. The integration uses session-owned inventory, borrowers, and loans. Persistent storage and staff authentication remain open. [M2 design and UML][architecture]

## Install, build, and run

Use a GitHub account with access to the team repository. Obtain the source and open a terminal in its root directory. For the verified integrated build, check out the merged commit shown below. A source build requires CMake 3.20+, a C++17 compiler, and the selected build tool. Test-enabled configuration downloads GoogleTest 1.18.0 if it is uncached. [Repository][repo] · [Build configuration][cmake]

```text
git clone https://github.com/Toby0918/cs410-equipment-lending-system.git
cd cs410-equipment-lending-system
git switch --detach 6a750ec956ee28eded96fac63dedc5a7710ee313
```

### Windows PowerShell with Ninja

Run from the repository root with `cmake`, `ctest`, `ninja`, and the compiler available in the terminal. Enter `0` in the application to return to the shell.

```powershell
$cs410M5Build = Join-Path $env:TEMP ("cs410-m5-" + [guid]::NewGuid().ToString("N"))
cmake -S . -B "$cs410M5Build" -G Ninja -DBUILD_TESTING=ON
cmake --build "$cs410M5Build"
ctest --test-dir "$cs410M5Build" --output-on-failure --no-tests=error
& "$cs410M5Build\equipment_lending.exe"
```

### Ubuntu with the CI build configuration

Run from the repository root with the compiler and CMake's default build tool available.

```bash
cs410_m5_build=$(mktemp -d)
cmake -S . -B "$cs410_m5_build" -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build "$cs410_m5_build" --parallel 2
ctest --test-dir "$cs410_m5_build" --build-config Debug --output-on-failure --no-tests=error
"$cs410_m5_build/equipment_lending"
```

For an application-only build, configure a fresh build directory with `-DBUILD_TESTING=OFF` and skip CTest. [README build instructions][readme] · [CI steps][workflow]

## Release notes draft

The integrated CLI can search and filter the same inventory used for checkout and return. Staff can register a borrower, check out an item, see its loan ID and due date, return it with a recorded condition, and list overdue open loans. Good returns make the item available. Damaged returns require a description and send the item to maintenance. All 101 tests passed on the merged build. [README][readme] · [Main Ubuntu CI][ci] · [PR #50][integration-pr]

## Demonstration

Start the executable from a fresh session. It displays `Sample inventory` and a seven-day rehearsal loan period. Enter each value in the table on a separate line. The dates and records are demo data. [Scripted CLI checks][flow-tests]

| Step | Pass condition |
| --- | --- |
| Choose `1` and enter `CaMeRa`. | Search lists `CAM-001` and `CAM-002`, with `Matches: 2`. |
| Choose `3`. Enter `U1001`, `Demo Student`, `student@example.test`, then `1` for Student. | The CLI confirms `Registered borrower U1001.` |
| Choose `4`. Enter `CAM-001`, `U1001`, and `2026-12-05`. Choose `2`, then `2` for On loan, and enter `Camera`. | Checkout creates `L-0001`, due `2026-12-12`. Availability lists the borrower, due date, and loan ID. |
| Use `6` to check `2026-12-12`, then use `6` again for `2026-12-13`. Try `4` with `CAM-002`, `U1001`, and `2026-12-13`. | The first overdue query is empty. The second lists `L-0001`, and the new checkout is rejected with that loan ID. |
| Choose `5`. Enter `CAM-001`, `L-0001`, `2026-12-13`, then `1` for Good. | The return closes the loan. The item appears under Available, and the overdue query for December 13 is empty. |
| Check out `CAM-002` to `U1001` on `2026-12-13`. Choose `5`, enter `CAM-002`, `L-0002`, `2026-12-13`, and `2` for Minor damage. Leave the description blank, then repeat with `Bent bracket`. | The blank description is rejected and the item remains on loan. The valid return places the item under maintenance. Trying to return `L-0002` again is rejected. |
| Enter `0`. | The CLI exits. |

## Known issues and technical debt

| Area | Status and remaining work |
| --- | --- |
| Inventory operations and persistence | The CLI starts with four sample items. Adding items is exposed by the inventory API. Staff-facing inventory entry, update and retirement, and storage across restarts remain open. [Inventory #2][issue2] · [Application entry point][main] |
| Staff access and input | Staff workflows are available directly from the menu. Staff authorization is open. Borrower IDs are trimmed, and staff must enter asset tags and loan IDs exactly as displayed. [Staff authorization #12][issue12] · [PR #50][integration-pr] |
| Return status and consistency | Good returns move the item to Available. Every non-Good condition moves it to UnderMaintenance. Confirm the production condition mapping, including the Major Damage criterion in #15. Automated tests cover rejected and duplicate returns and preserve the original loan and equipment state. [Equipment implementation][equipment] · [Return #15][issue15] · [CLI scenario test][flow-tests] |
| Lending policy | The demo uses seven days and a date-only overdue comparison. Confirm production type-specific periods, borrower limits, cutoff and time zone, and how calendar boundaries and days overdue are calculated. [Borrowers #3][issue3] · [Checkout #14][issue14] · [Due dates #20][issue20] |

## Before publishing and submitting

- [ ] Record the release tag and commit, run a fresh build and CTest on that commit, and link the matching CI run. Record the actual test count and which integrated scenarios passed. [CMake CI][workflow]
- [x] Update the README, architecture summary, release notes, and known issues against the verified integrated build.
- [ ] Rehearse the demo on the release commit and confirm the team's booked slot and Canvas submission entry. [CS410 syllabus, p. 9][syllabus] · [Demo announcement][demo-announcement]
- [ ] Ask everyone in #project-5 to review the candidate commit or tag, release draft, and matching CI and test results. Complete peer review before publishing. [Branch and PR rules][review-rule]
- [ ] Verify that the package points at the release candidate. Classroom Demo v2 is a prerelease for commit `3d28849d7e02519767a5c83a2ccba740a95dfefd`. Publish the M5 package from the verified final candidate. [Classroom Demo v2 prerelease][demo-v2]

[repo]: https://github.com/Toby0918/cs410-equipment-lending-system
[commit]: https://github.com/Toby0918/cs410-equipment-lending-system/commit/6a750ec956ee28eded96fac63dedc5a7710ee313
[ci]: https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/47673111185
[syllabus]: https://umassboston.instructure.com/courses/45539/files/5226823?wrap=1
[demo-announcement]: https://discord.com/channels/1546915666207051836/1546915666840395909/1577913279916023868
[release-checklist]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/44
[review-rule]: BRANCH_AND_PR.md#pre-release-review
[include]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/6a750ec956ee28eded96fac63dedc5a7710ee313/include
[src]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/6a750ec956ee28eded96fac63dedc5a7710ee313/src
[tests]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/6a750ec956ee28eded96fac63dedc5a7710ee313/tests
[cmake]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/CMakeLists.txt
[workflow]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/.github/workflows/ci.yml
[readme]: ../README.md
[architecture]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/docs/Project5_Milestone2_Architecture_Design_2026-10-16.md
[design-pdf]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/docs/Project5_Milestone2_Architecture_Design_2026-10-16.pdf
[main]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/src/main.cpp
[equipment]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/src/Equipment.cpp
[loan]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/src/Loan.cpp
[issues]: https://github.com/Toby0918/cs410-equipment-lending-system/issues
[backlog]: https://github.com/users/Toby0918/projects/2
[issue2]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/2
[issue3]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/3
[issue14]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/14
[issue15]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/15
[issue20]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/20
[demo-v2]: https://github.com/Toby0918/cs410-equipment-lending-system/releases/tag/cs410-demo-2026-11-24-v2
[return-pr]: https://github.com/Toby0918/cs410-equipment-lending-system/pull/41
[integration-pr]: https://github.com/Toby0918/cs410-equipment-lending-system/pull/50
[inventory]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/src/EquipmentInventory.cpp
[lending-service]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/src/LendingService.cpp
[flow-tests]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/6a750ec956ee28eded96fac63dedc5a7710ee313/tests/lending_flow_cli.cmake
[issue12]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/12
