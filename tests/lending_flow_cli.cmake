set(input_file "${CMAKE_CURRENT_BINARY_DIR}/lending_flow_cli.txt")
file(WRITE "${input_file}"
    "3\nU1001\nDemo Student\nstudent@example.test\n1\n"
    "4\nCAM-001\n U1001 \n2026-12-05\n"
    "2\n2\nCamera\n"
    "6\n2026-12-12\n6\n2026-12-13\n"
    "4\nCAM-002\nU1001\n2026-12-13\n"
    "5\nCAM-001\nL-0001\n2026-12-13\n1\n"
    "2\n1\nCamera\n"
    "6\n2026-12-13\n"
    "4\nCAM-002\nU1001\n2026-12-13\n"
    "5\nCAM-002\nL-0002\n2026-12-13\n2\n\n"
    "2\n2\nCamera\n"
    "5\nCAM-002\nL-0002\n2026-12-13\n2\nBent bracket\n"
    "2\n3\nCamera\n"
    "5\nCAM-002\nL-0002\n2026-12-13\n1\n0\n"
)

execute_process(
    COMMAND "${APP_EXECUTABLE}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 10
)

if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Lending CLI exited with ${result}: ${errors}")
endif()

# Check events in chronological order so an early status cannot pass a later check.
set(remaining "${output}")
foreach(expected IN ITEMS
    "Registered borrower U1001."
    "Checked out CAM-001 as L-0001. Due 2026-12-12."
    "CAM-001 | Digital Camera | Camera | On loan | Borrower U1001 | Due 2026-12-12 | Loan L-0001"
    "No overdue loans."
    "L-0001 | CAM-001 | U1001 | Due 2026-12-12"
    "The borrower has overdue loans (L-0001)"
    "Returned CAM-001."
    "CAM-001 | Digital Camera | Camera | Available"
    "No overdue loans."
    "Checked out CAM-002 as L-0002. Due 2026-12-20."
    "A damaged return needs a damage description"
    "CAM-002 | Action Camera | Camera | On loan | Borrower U1001 | Due 2026-12-20 | Loan L-0002"
    "Returned CAM-002."
    "CAM-002 | Action Camera | Camera | Under maintenance"
    "No open loan for asset tag CAM-002 and loan ID L-0002"
)
    string(FIND "${remaining}" "${expected}" location)
    if(location EQUAL -1)
        message(FATAL_ERROR "Missing lending event '${expected}' in order:\n${output}")
    endif()
    string(LENGTH "${expected}" length)
    math(EXPR after "${location} + ${length}")
    string(SUBSTRING "${remaining}" ${after} -1 remaining)
endforeach()
