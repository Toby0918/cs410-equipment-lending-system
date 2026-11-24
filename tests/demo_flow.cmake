# Check the two classroom features using the same running process.
set(input_file "${CMAKE_CURRENT_BINARY_DIR}/demo_flow_input.txt")
file(WRITE "${input_file}"
    "1\n  CaMeRa  \n2\nCAM-001\n2\nCAM-001\n1\ncamera\n"
    "3\nCAM-001\n1\n1\ncamera\n2\nCAM-001\n3\nCAM-001\n2\n"
    "1\ncamera\n2\nCAM-001\n2\nUNKNOWN\n1\nlaptop\n1\n   \n4\nCAM-002\n5\nCAM-002\n2\nCAM-002\n3\nCAM-002\n4\n5\nCAM-002\n1\ncamera\n0\n"
)

execute_process(
    COMMAND "${DEMO_APP}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 10
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR "Demo exited with ${result}: ${errors}")
endif()

foreach(expected IN ITEMS
    "CAM-001 | Digital Camera | Available"
    "CAM-002 | Action Camera | Available"
    "Matches: 2"
    "Checked out: CAM-001 | Digital Camera | On loan"
    "Checkout blocked: only available equipment can be checked out"
    "CAM-001 | Digital Camera | On loan"
    "Returned: CAM-001 | Digital Camera | Available"
    "CAM-001 | Digital Camera | Available"
    "Checked out: CAM-001 | Digital Camera | On loan"
    "Returned: CAM-001 | Digital Camera | Under maintenance"
    "CAM-001 | Digital Camera | Under maintenance"
    "Checkout blocked: only available equipment can be checked out"
    "Equipment not found."
    "No matching equipment."
    "Please enter a nonblank keyword."
    "CAM-002 | Action Camera | Available"
    "Category: Camera"
    "Model: HERO12"
    "Serial number: DEMO-002"
    "Damage status blocked: only equipment under maintenance can be marked damaged"
    "Checked out: CAM-002 | Action Camera | On loan"
    "Returned: CAM-002 | Action Camera | Under maintenance"
    "Marked damaged: CAM-002 | Action Camera | Damaged"
    "CAM-002 | Action Camera | Damaged"
)
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Expected '${expected}' in remaining demo output:\n${output}")
    endif()
    string(LENGTH "${expected}" length)
    math(EXPR next "${position} + ${length}")
    string(SUBSTRING "${output}" "${next}" -1 output)
endforeach()
