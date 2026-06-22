cmake_minimum_required(VERSION 3.16)

project(mini_banco_dados_cpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(minidb_core
    src/database.cpp
    src/command_parser.cpp
)

target_include_directories(minidb_core PUBLIC include)

add_executable(mini-db src/main.cpp)
target_link_libraries(mini-db PRIVATE minidb_core)

enable_testing()

add_executable(minidb_tests
    tests/test_main.cpp
)
target_link_libraries(minidb_tests PRIVATE minidb_core)

add_test(NAME minidb_tests COMMAND minidb_tests)
