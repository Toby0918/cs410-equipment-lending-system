# Project 5 Final Engineering Release Draft

**University Equipment Lending System · CS410 Fall 2026 · Status as of December 4, 2026**

| Build | Verified behavior | Evidence |
| --- | --- | --- |
| `main` at `c89e91f` | The CLI searches four sample items. The library includes the borrower registry from #45 and the return logic from #41. | [Baseline commit][commit] · [Ubuntu CTest 60/60][ci] |
| Rehearsal at `89ed425` | Draft #46 also offers availability filtering on sample items and borrower registration in the CLI session. | [Draft PR #46][borrower-cli-pr] · [Ubuntu CTest 67/67][rehearsal-ci] |

The final release depends on the shared inventory and lending service, followed by end-to-end checkout and return verification.

Milestone 5 is due **December 8**. The final package includes source, automated tests, build and CI configuration, requirements, updated architecture and design, documentation, install and run instructions, release notes, known issues, and technical debt. Fletcher announced final demos on **December 8 or 10**. Each team books one slot and prepares 3–4 slides and a live demo. Everyone should participate, with ten minutes total including questions. The team's slot and the Canvas submission entry are pending confirmation. [CS410 syllabus, p. 9][syllabus] · [Demo announcement][demo-announcement] · [Team schedule][release-checklist]

## Source, requirements, and architecture

| Deliverable | Baseline evidence |
| --- | --- |
| Source and automated tests | [Public headers][include] · [C++ source][src] · [Unit and CLI tests][tests] |
| Build, CI, and usage | [CMakeLists.txt][cmake] · [GitHub Actions workflow][workflow] · [README][readme] |
| Requirements | *FS2026_CS410_Projects.pdf*, PDF p. 8 (printed p. 7) · [Tracked requirements and acceptance criteria][issues] · [M1 product backlog][backlog] · [M2 design, §6 requirement mapping][architecture] |
| Architecture and design | [M2 design and UML][architecture] · [Submitted M2 design PDF][design-pdf] · M5 baseline update below |

### M5 architecture baseline

- CMake builds the `equipment_lending` CLI and the `lending_core` C++17 library. The application and GoogleTest executable link to the same library. CTest adds startup and CLI search checks to the discovered unit tests. [Build configuration][cmake] · [CLI scenario tests][cli-tests]
- The CLI owns a local vector of four sample `Equipment` objects. It reads a search keyword, passes each name to the matching function, and prints the asset tag, name, and status of each match. The search supports case-insensitive English substring matching and trims surrounding ordinary spaces. [Application entry point][main] · [Name matching][name-search]
- `lending_core` includes `Equipment`, `Date`, `Loan`, and `ReturnRecord`. A `Loan` stores item and borrower identifiers, checkout and due dates, and an optional `ReturnRecord`. The loan model reports overdue only when the loan is open and the supplied date is after its due date. Production due-date and cutoff policy remains open. [Domain source][src] · [Loan implementation][loan] · [Availability and overdue #16][issue16] · [Due dates #20][issue20]
- `BorrowerRegistry` retains borrowers by university ID and rejects duplicates. The lending service will supply current loan counts and overdue context when it calls the borrower eligibility check. [Merged PR #45][borrower-pr]
- The M2 design shows the planned inventory, type catalog, borrower registry, and lending service boundaries. Update the UML and acceptance evidence against the final integrated commit when those boundaries and APIs are implemented. [M2 design and UML][architecture]

### Return coordination in PR #41

PR #41 added standalone return coordination and seven fixture-based tests. The regression test checks that a return rejected by the equipment state leaves the loan and equipment unchanged. All 46 tests passed on Windows and Ubuntu for PR #41. These tests also pass on the December 4 baseline. Staff checkout and return remain pending in the CLI. [PR #41][return-pr] · [PR Ubuntu CI][return-ci] · [Main Ubuntu CI][ci]

## Install, build, and run

Use a GitHub account with access to the team repository. Obtain the source and open a terminal in its root directory. For the December 4 baseline, check out `c89e91f` as shown below. To rehearse the draft CLI, use `89ed42521ab6ff399f247879ac3eef035f7ba7d7` in the same command. A source build requires CMake 3.20+, a C++17 compiler, and the selected build tool. Test-enabled configuration downloads GoogleTest 1.18.0 if it is uncached. [Repository][repo] · [Build configuration][cmake]

```text
git clone https://github.com/Toby0918/cs410-equipment-lending-system.git
cd cs410-equipment-lending-system
git switch --detach c89e91f839dc30cf57db701c3231360f5d0de0fc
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

The baseline CLI searches four sample items by full or partial name and displays their asset tags and status. The shared library includes borrower registration and eligibility decisions, loan dates, and return records. The December 4 baseline passed 60 tests on Ubuntu, including the CLI search scenarios. The draft CLI adds availability filtering and borrower registration. Shared inventory, checkout, return, and overdue reporting as staff workflows remain pending. [README][readme] · [Main Ubuntu CI][ci] · [Draft PR #46][borrower-cli-pr] · [Project issues][issues]

## Demonstration

### Repeatable on the pinned baseline

Build and run the executable using the commands above. Confirm the startup screen displays `Sample inventory` and offers `1. Search equipment by name` and `0. Exit`. Enter each value on its own line. [Application entry point][main] · [Scripted CLI checks][cli-tests]

| Step | Pass condition |
| --- | --- |
| Enter `1` and search for `CaMeRa` with two ordinary spaces on either side. | The application prints `CAM-001 \| Digital Camera \| Available` and `CAM-002 \| Action Camera \| Available`, followed by `Matches: 2`. |
| Enter `1` and search for `laptop`. | The application prints `No matching equipment found.` |
| Enter `1` and press Enter at the keyword prompt. | The application prints `Please enter a nonblank keyword.` |
| Enter `0`. | The application exits with status 0. |

### Additional checks on the rehearsal build

Use the draft build at `89ed425` and synthetic data. A clean Windows x64 build passed all 67 tests. After extracting the rehearsal ZIP, the same executable passed the three search cases, availability filtering, and borrower registration with only Windows system directories on PATH. [Rehearsal CI][rehearsal-ci]

| Step | Pass condition |
| --- | --- |
| Choose `2`, then `1` for Available, then enter `Camera`. | The two cameras appear with Available status. |
| Choose `3`. Enter `U1001`, `Demo Student`, `student@example.test`, and `1` for Student. | The CLI confirms `Registered borrower U1001.` |
| Repeat the registration with `U1001`. | The CLI rejects the duplicate and allows another registration attempt. |

### Integrated demo to rehearse after merge

Use the final release candidate and confirm the staff-facing entry points and fixtures before assigning exact demo inputs.

1. **Register and find equipment.** Add a new item and search using its name or a substring. The authoritative record appears by asset tag with status `Available`. A duplicate tag is rejected and leaves the original record intact. [Name search #1][issue1] · [Inventory #2][issue2]
2. **Register a borrower and check out an item.** Use a borrower eligible under the agreed rules. Checkout creates one loan against the live asset tag and borrower ID, shows the due date derived from the agreed policy, and changes the item to `OnLoan`. A rejected checkout leaves the state unchanged. [Borrowers #3][issue3] · [Checkout #14][issue14] · [Due dates #20][issue20]
3. **Process returns and verify state.** A Good return records the date and condition, closes the active loan, and makes the item `Available`. A described non-Good return records its details and keeps the item non-lendable, with the exact status checked against the confirmed mapping. A repeated return or a non-Good return with a blank description is rejected without an additional record or partial update. [Return processing #15][issue15] · [Equipment condition #21][issue21]
4. **Verify availability and overdue output.** Show the current borrower and due date for an item on loan. Demonstrate the overdue rule on either side of the agreed cutoff and confirm a closed loan is excluded from the current overdue view. [Availability and overdue #16][issue16]

## Known issues and technical debt

| Area | Status and remaining work |
| --- | --- |
| Inventory and borrower dependencies | DJ's shared inventory and catalog APIs are pending. The borrower registry from #45 is on main, and the CLI entry is in draft #46. The lending service still needs to supply live loan context and report the overdue loan ID when that loan blocks checkout. [Inventory #2][issue2] · [Borrowers #3][issue3] · [Merged PR #45][borrower-pr] · [Draft PR #46][borrower-cli-pr] |
| Checkout and return integration | Inferno owns #14 and #15. PR #41 added and tested standalone model-level return coordination on main. The shared records and staff-facing checkout and return workflows remain pending. [Checkout #14][issue14] · [Return #15][issue15] · [Merged PR #41][return-pr] |
| Return status and consistency | The `Equipment` model currently maps Good to `Available` and every non-Good condition to `UnderMaintenance`. Issue #15 leaves the production mapping pending and includes a conditional Major Damage to `Damaged` criterion. Confirm the mapping and verify that a failed return leaves loan and equipment state consistent. [Equipment implementation][equipment] · [Return #15][issue15] |
| Lending policy | The team still needs to confirm type-specific loan periods, calendar rules, cutoff time, time zone, boundary behavior, and how days overdue are calculated. Checkout and overdue reporting need to use the same rules. Borrower limits and exact eligibility validation also remain open. [Borrowers #3][issue3] · [Checkout #14][issue14] · [Availability and overdue #16][issue16] · [Due dates #20][issue20] |
| Sample data and architecture drift | The current CLI uses four hard-coded records. Wire it to authoritative inventory and update the M2 ownership and interface diagrams against the final release commit. Loan-history ownership and restart behavior remain open design questions. [Application entry point][main] · [M2 design, §7][architecture] |

## Before publishing and submitting

- [ ] Record the release tag and commit, run a fresh build and CTest on that commit, and link the matching CI run. Record the actual test count and which integrated scenarios passed. [CMake CI][workflow]
- [ ] Update the README, architecture, release notes, and known issues against the release commit. Rehearse the demo on that commit and confirm the team's booked slot and Canvas submission entry. [CS410 syllabus, p. 9][syllabus] · [Demo announcement][demo-announcement]
- [ ] Ask everyone in #project-5 to review the candidate commit or tag, release draft, and matching CI and test results. Complete peer review before publishing. [Branch and PR rules][review-rule]
- [ ] Verify that the package points at the release candidate. Classroom Demo v2 is a prerelease for commit `3d28849d7e02519767a5c83a2ccba740a95dfefd`. Publish the M5 package from the verified final candidate. [Classroom Demo v2 prerelease][demo-v2]

[repo]: https://github.com/Toby0918/cs410-equipment-lending-system
[commit]: https://github.com/Toby0918/cs410-equipment-lending-system/commit/c89e91f839dc30cf57db701c3231360f5d0de0fc
[ci]: https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/47192526336
[syllabus]: https://umassboston.instructure.com/courses/45539/files/5226823?wrap=1
[demo-announcement]: https://discord.com/channels/1546915666207051836/1546915666840395909/1577913279916023868
[release-checklist]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/44
[review-rule]: BRANCH_AND_PR.md#pre-release-review
[borrower-pr]: https://github.com/Toby0918/cs410-equipment-lending-system/pull/45
[borrower-cli-pr]: https://github.com/Toby0918/cs410-equipment-lending-system/pull/46
[rehearsal-ci]: https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/47193214958
[include]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/c89e91f839dc30cf57db701c3231360f5d0de0fc/include
[src]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/c89e91f839dc30cf57db701c3231360f5d0de0fc/src
[tests]: https://github.com/Toby0918/cs410-equipment-lending-system/tree/c89e91f839dc30cf57db701c3231360f5d0de0fc/tests
[cmake]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/CMakeLists.txt
[workflow]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/.github/workflows/ci.yml
[readme]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/README.md
[architecture]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/docs/Project5_Milestone2_Architecture_Design_2026-10-16.md
[design-pdf]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/docs/Project5_Milestone2_Architecture_Design_2026-10-16.pdf
[main]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/src/main.cpp
[name-search]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/src/name_search.cpp
[equipment]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/src/Equipment.cpp
[loan]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/src/Loan.cpp
[cli-tests]: https://github.com/Toby0918/cs410-equipment-lending-system/blob/c89e91f839dc30cf57db701c3231360f5d0de0fc/tests/search_cli.cmake
[issues]: https://github.com/Toby0918/cs410-equipment-lending-system/issues
[backlog]: https://github.com/users/Toby0918/projects/2
[issue1]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/1
[issue2]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/2
[issue3]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/3
[issue14]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/14
[issue15]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/15
[issue16]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/16
[issue20]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/20
[issue21]: https://github.com/Toby0918/cs410-equipment-lending-system/issues/21
[demo-v2]: https://github.com/Toby0918/cs410-equipment-lending-system/releases/tag/cs410-demo-2026-11-24-v2
[return-pr]: https://github.com/Toby0918/cs410-equipment-lending-system/pull/41
[return-ci]: https://github.com/Toby0918/cs410-equipment-lending-system/actions/runs/46775766866
