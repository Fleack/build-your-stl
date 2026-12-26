option(BYS_REFERENCE_TESTS "Build and register exercise tests against reference implementations" OFF)

find_package(Python3 3.11 REQUIRED COMPONENTS Interpreter)

include("${CMAKE_CURRENT_LIST_DIR}/AddBysExercise.cmake")

file(GLOB manifests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/*/exercise.toml")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/tools/exercise_catalog.py"
    "${PROJECT_SOURCE_DIR}/tools/generate_exercises.py"
    ${manifests}
)

set(generated "${CMAKE_CURRENT_BINARY_DIR}/exercise_catalog.cmake")
execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/generate_exercises.py"
        "${PROJECT_SOURCE_DIR}" "${generated}"
    RESULT_VARIABLE catalog_result
    ERROR_VARIABLE catalog_error
)
if(NOT catalog_result STREQUAL "0")
    message(FATAL_ERROR "Could not load exercise catalog: ${catalog_error}")
endif()
include("${generated}")
