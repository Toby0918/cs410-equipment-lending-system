# CS410 Project 5 classroom demo

This classroom build uses sample inventory to show how lending staff can find an item by name and follow its availability through checkout and return. Changes stay in memory for the current session.

## Run on Windows

Extract the Windows x64 download and open `CS410_Project5_Demo.exe`. From the menu, enter `1` and search for `  CaMeRa  `. Both cameras should appear with their asset tags and statuses. Enter `2`, then `CAM-001`, to check out the digital camera. Search again to see `On loan`. A second checkout of the same item is rejected.

Enter `3`, then `CAM-001`, then `1` for a good return. The camera is available again. To show the damaged-return case, check it out again and return it with condition `2`. Search again to see `Under maintenance`. Enter `0` to exit. Closing and reopening the program resets the sample inventory.

## Integration

PR #35 supplies the name-matching function and its tests. PR #38 supplies the `Equipment` class and state-transition tests. PR #39 supplies the CMake `lending_core` target shared by the app and the tests. On this demo branch, the equipment source and tests use the standard `src/` and `tests/` paths. The interactive demo uses those existing interfaces to work with an in-memory sample inventory.

Borrower eligibility, due dates, loan records, and persistent inventory are outside this classroom build. PR #36 contains draft loan-related declarations. The demonstration entry point, sample data, integration test, and documentation were prepared with Codex assistance.

## Build and test from source

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```

The Windows release was built with MSVC using `-DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded` with the Ninja generator. CTest covers the existing search and equipment tests and the classroom flow across multiple actions in one session.
