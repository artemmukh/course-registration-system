cmake_minimum_required(VERSION 3.16)
project(CourseRegistrationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_QT_GUI "Build optional Qt6 Widgets GUI (Phase 2)" OFF)

# Core static library (zero UI dependencies, pure C++17, manual data structures)
add_library(ds_core STATIC
    src/student_list.cpp
    src/waiting_queue.cpp
    src/course.cpp
    src/undo_stack.cpp
    src/search_sort.cpp
    src/registration_system.cpp
)
target_include_directories(ds_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(ds_core PRIVATE -Wall -Wextra -Wpedantic)

# Mandatory menu-driven CLI application
add_executable(course_reg_cli
    src/cli_menu.cpp
    src/main.cpp
)
target_link_libraries(course_reg_cli PRIVATE ds_core)
target_compile_options(course_reg_cli PRIVATE -Wall -Wextra -Wpedantic)

# Automated unit and edge-case test suite
add_executable(course_reg_tests
    tests/test_system.cpp
)
target_link_libraries(course_reg_tests PRIVATE ds_core)
target_compile_options(course_reg_tests PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_test(NAME CoreSystemTests COMMAND course_reg_tests)
