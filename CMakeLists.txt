cmake_minimum_required(VERSION 4.4)
project(AoC2026)

set(CMAKE_CXX_STANDARD 20)

#libraries
add_library(matrix INTERFACE)
target_sources(matrix INTERFACE Includes/Matrix.h)
target_include_directories(matrix INTERFACE "${PROJECT_SOURCE_DIR}/Includes")

#testing
add_executable(matrix_testing Testing/MatrixTest.cpp)
target_link_libraries(matrix_testing matrix)

#Day1
add_executable(day1_part1 Day1/Part1/d1_p1.cpp)
add_executable(day1_part2 Day1/Part2/d1_p2.cpp)

#Day2
add_executable(day2_part1 Day2/Part1/d2_p1.cpp)
add_executable(day2_part2 Day2/Part2/d2_p2.cpp)

#Day3
add_executable(day3_part1 Day3/Part1/d3_p1.cpp)
target_link_libraries(day3_part1 matrix)
add_executable(day3_part2 Day3/Part2/d3_p2.cpp)
target_link_libraries(day3_part2 matrix)

#Day4
add_executable(day4_part1 Day4/Part1/d4_p1.cpp)
add_executable(day4_part2 Day4/Part2/d4_p2.cpp)

#Day5
add_executable(day5_part1 Day5/Part1/d5_p1.cpp)
add_executable(day5_part2 Day5/Part2/d5_p2.cpp)

#Day6
add_executable(day6_part1 Day6/Part1/d6_p1.cpp)
target_link_libraries(day6_part1 matrix)

