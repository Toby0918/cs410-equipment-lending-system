# Define the input and expected output for each CLI search scenario.
# 为每个命令行搜索场景指定输入和预期输出。
if(SEARCH_CASE STREQUAL "matches")
    set(input "1\n  CaMeRa  \n0\n")
    set(expected
        "CAM-001 | Digital Camera | Available"
        "CAM-002 | Action Camera | Available"
        "Matches: 2"
    )
    set(unexpected "USB Microphone" "Tripod" "No matching equipment found.")
elseif(SEARCH_CASE STREQUAL "no_matches")
    set(input "1\nlaptop\n0\n")
    set(expected "No matching equipment found.")
    set(unexpected "Matches:" "CAM-001" "Please enter a nonblank keyword.")
elseif(SEARCH_CASE STREQUAL "empty_input")
    set(input "1\n\n0\n")
    set(expected "Please enter a nonblank keyword.")
    set(unexpected "Matches:" "CAM-001" "No matching equipment found.")
else()
    message(FATAL_ERROR "Unknown search case: ${SEARCH_CASE}")
endif()

# Give each scenario its own input file so the cases can run in parallel.
# 每个场景使用单独的输入文件，便于并行执行。
set(input_file "${CMAKE_CURRENT_BINARY_DIR}/search_cli_${SEARCH_CASE}.txt")
file(WRITE "${input_file}" "${input}")

execute_process(
    COMMAND "${APP_EXECUTABLE}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 10
)

if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Search CLI exited with ${result}: ${errors}")
endif()

foreach(line IN LISTS expected)
    string(FIND "${output}" "${line}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Expected '${line}' in search CLI output:\n${output}")
    endif()
endforeach()

foreach(line IN LISTS unexpected)
    string(FIND "${output}" "${line}" position)
    if(NOT position EQUAL -1)
        message(FATAL_ERROR "Unexpected '${line}' in search CLI output:\n${output}")
    endif()
endforeach()
