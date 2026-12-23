cmake_minimum_required(VERSION 3.16)
project(Watermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(watermark main.cpp bmp.cpp)

# Тесты запускаются через CTest.
enable_testing()
add_executable(watermark_tests tests.cpp bmp.cpp)

add_test(NAME bmp_tests
         COMMAND watermark_tests "${CMAKE_CURRENT_SOURCE_DIR}/examples")
add_test(NAME cli_example
         COMMAND watermark
         "${CMAKE_CURRENT_SOURCE_DIR}/examples/original.bmp"
         "${CMAKE_CURRENT_SOURCE_DIR}/examples/watermark.bmp"
         "${CMAKE_CURRENT_BINARY_DIR}/cli_result.bmp")
add_test(NAME cli_no_arguments COMMAND watermark)
set_tests_properties(cli_no_arguments PROPERTIES WILL_FAIL TRUE)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(watermark PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(watermark_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
