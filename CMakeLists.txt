cmake_minimum_required(VERSION 3.16)
project(detmath LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(DTM_USE_DOUBLE "Use 64-bit double precision instead of 32-bit float" OFF)

add_library(detmath INTERFACE)
target_include_directories(detmath INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(DTM_USE_DOUBLE)
    target_compile_definitions(detmath INTERFACE DTM_USE_DOUBLE)
endif()

# Only compile unit tests when detmath is built standalone (not as a subproject)
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    enable_testing()

    set(DETMATH_TESTS
        test_vec3
        # test_quat
        # test_mat3
    )

    foreach(TEST_NAME IN LISTS DETMATH_TESTS)
        add_executable(${TEST_NAME} tests/${TEST_NAME}.c)
        target_link_libraries(${TEST_NAME} PRIVATE detmath m)
        target_compile_options(${TEST_NAME} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
            -Wdouble-promotion
            -Wfloat-equal
            -Wundef
            -Werror
        )
        add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    endforeach()
endif()
