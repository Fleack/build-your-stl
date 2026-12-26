function(bys_add_exercise directory standard_header reference_file)
    get_filename_component(exercise "${directory}" NAME)
    add_library("bys_${exercise}" INTERFACE)
    target_include_directories("bys_${exercise}" INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/${directory}/include")
    target_compile_features("bys_${exercise}" INTERFACE cxx_std_20)
    if(BYS_REFERENCE_TESTS)
        set(reference_include "${CMAKE_CURRENT_BINARY_DIR}/reference/${exercise}")
        set(reference_header "${reference_include}/bys/${exercise}.hpp")
        if(NOT reference_file STREQUAL "")
            configure_file("${reference_file}" "${reference_header}" COPYONLY)
        else()
            set(standard_aliases "using std::${exercise};")
            foreach(symbol IN LISTS ARGN)
                string(APPEND standard_aliases "\nusing std::${symbol};")
            endforeach()
            configure_file("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/reference/std_alias.hpp.in"
                "${reference_header}" @ONLY)
        endif()
        target_include_directories("bys_${exercise}" BEFORE INTERFACE "${reference_include}")
    endif()
endfunction()

function(bys_add_stage directory number source stage_count)
    get_filename_component(exercise "${directory}" NAME)
    set(stage "${exercise}_stage_${number}")
    set(objects "bys_${stage}_objects")
    add_library(${objects} OBJECT EXCLUDE_FROM_ALL "${CMAKE_CURRENT_SOURCE_DIR}/${directory}/tests/${source}")
    target_link_libraries(${objects} PRIVATE "bys_${exercise}" bys_test_main)

    set(target "${stage}_tests")
    if(BYS_REFERENCE_TESTS AND number EQUAL stage_count)
        add_executable(${target})
    else()
        add_executable(${target} EXCLUDE_FROM_ALL)
    endif()
    foreach(index RANGE 1 ${number})
        target_link_libraries(${target} PRIVATE "bys_${exercise}_stage_${index}_objects")
    endforeach()
    target_link_libraries(${target} PRIVATE "bys_${exercise}" bys_test_main)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${directory}")

    if(BYS_REFERENCE_TESTS AND number EQUAL stage_count)
        set(test_name "exercise.${exercise}")
        add_test(NAME "${test_name}" COMMAND ${target})
        set_tests_properties("${test_name}" PROPERTIES TIMEOUT 30)
    endif()
    add_custom_target(${stage}
        COMMAND "$<TARGET_FILE:${target}>"
        DEPENDS ${target}
        USES_TERMINAL
        VERBATIM
    )
endfunction()
