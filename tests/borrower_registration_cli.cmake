# Register a borrower, reject the same ID, then recover from two invalid submissions.
set(input_file "${CMAKE_CURRENT_BINARY_DIR}/borrower_registration_cli.txt")
file(WRITE "${input_file}"
    "3\nU1001\nDemo Student\nstudent@example.test\n1\n"
    "3\n \tU1001 \nAnother Borrower\nother@example.test\n2\n"
    "3\nU1002\n \nblank@example.test\n1\n"
    "3\nU1002\nDemo Faculty\nfaculty@example.test\n9\n"
    "3\nU1002\nDemo Faculty\nfaculty@example.test\n2\n"
    "0\n"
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
    message(FATAL_ERROR "Borrower registration CLI exited with ${result}: ${errors}")
endif()

foreach(expected IN ITEMS
    "Registered borrower U1001."
    "Borrower ID U1001 is already registered."
    "Borrower name is required."
    "Choose 1 for Student or 2 for Faculty."
    "Registered borrower U1002."
)
    string(FIND "${output}" "${expected}" location)
    if(location EQUAL -1)
        message(FATAL_ERROR "Expected '${expected}' in borrower registration output:\n${output}")
    endif()
endforeach()

string(REGEX MATCHALL "Registered borrower U100[12][.]" registrations "${output}")
list(LENGTH registrations registration_count)
if(NOT registration_count EQUAL 2)
    message(FATAL_ERROR "Expected exactly two successful registrations:\n${output}")
endif()
