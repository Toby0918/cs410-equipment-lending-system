# CS410 Project 5 classroom demo, v2

The demo uses sample inventory so lending staff can search for equipment, see its identifiers, and follow its status through checkout and return. Changes are held in memory for the current session.

## Run on Windows

Extract the Windows x64 ZIP and open `CS410_Project5_Demo.exe`. Press Enter after each entry.

For a quick demo, enter `1` and search for `CaMeRa`. Enter `4` and `CAM-001` to show the digital camera's category, model, serial number, asset tag, and status. Enter `2` and `CAM-001` to check out the camera, then search again to see `On loan`.

Enter `3`, `CAM-001`, then `1` for a good return. The camera becomes `Available`. The other return conditions are `2` for minor damage, `3` for major damage, and `4` for missing parts. Each puts a checked-out item into `Under maintenance`.

For the maintenance workflow, check out `CAM-002` with `2`, return it with `3` and condition `4`, then enter `5` and `CAM-002` to mark it `Damaged`. Equipment outside maintenance is rejected by option `5`. Enter `0` to exit and reopen the program to restore the starting inventory.

English and Chinese illustrated PDF guides are included in the Windows download and available separately on the release page.

## Integration

This version is based on the team main branch after PR #38. PR #35 supplies name matching and its tests, PR #38 supplies the Equipment model and status rules, and PR #39 supplies the shared `lending_core` build target. The demo uses those implementations directly.

Borrower eligibility, due dates, loan records, and persistent inventory are still pending. PR #36 is a draft for the loan interface. Codex assisted with the demo CLI, sample data, integration test, and documentation.

## Build and test from source

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```

The Windows executable is built with MSVC in Release mode and a static C++ runtime. The end-to-end CTest exercises search, equipment details, checkout, return, and maintenance status in a single session.
