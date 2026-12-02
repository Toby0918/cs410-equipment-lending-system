# Check all rows, a combined filter, an empty result, and an invalid status input.
set(input_file "${CMAKE_CURRENT_BINARY_DIR}/availability_cli.txt")
file(WRITE "${input_file}" "2\n0\n\n2\n1\nCamera\n2\n2\nCamera\n2\n7\n0\n")

execute_process(
    COMMAND "${APP_EXECUTABLE}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 10
)

if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Availability CLI exited with ${result}; ${errors}")
endif()

foreach(expected IN ITEMS
    "CAM-001 | Digital Camera | Camera | Available"
    "CAM-002 | Action Camera | Camera | Available"
    "AUD-001 | USB Microphone | Audio | Available"
    "ACC-001 | Tripod | Accessory | Available"
    "Items: 4"
    "Items: 2"
    "No equipment matches the selected filters."
    "Invalid status selection."
)
    string(FIND "${output}" "${expected}" location)
    if(location EQUAL -1)
        message(FATAL_ERROR "Expected '${expected}' in availability CLI output:\n${output}")
    endif()
endforeach()

string(REGEX MATCHALL "AUD-001" audio_rows "${output}")
list(LENGTH audio_rows audio_count)
if(NOT audio_count EQUAL 1)
    message(FATAL_ERROR "Audio inventory should appear only in the unfiltered view:\n${output}")
endif()
