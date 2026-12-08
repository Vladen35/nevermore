cmake_minimum_required(VERSION 3.16)
project(ScholarshipCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(COMMON_SOURCES
    structures.cpp
    input_utils.cpp
    file_manager.cpp
    accounts_module.cpp
    students_editor.cpp
    students_processing.cpp
)

add_executable(kursovaya
    main.cpp
    menus.cpp
    ${COMMON_SOURCES}
)

if(MSVC)
    target_compile_options(kursovaya PRIVATE /W4 /utf-8)
else()
    target_compile_options(kursovaya PRIVATE -Wall -Wextra -pedantic)
endif()

enable_testing()

add_executable(unit_tests
    tests/tests.cpp
    ${COMMON_SOURCES}
)

if(MSVC)
    target_compile_options(unit_tests PRIVATE /W4 /utf-8)
else()
    target_compile_options(unit_tests PRIVATE -Wall -Wextra -pedantic)
endif()

add_test(NAME UnitTests COMMAND unit_tests)
