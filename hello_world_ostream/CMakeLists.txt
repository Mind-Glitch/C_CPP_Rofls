set(PROJECT_NAME hw_ostream)
add_executable(${PROJECT_NAME} src/main.c)
set_target_properties(hw_ostream PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../build/out/${PROJECT_NAME}"
)
