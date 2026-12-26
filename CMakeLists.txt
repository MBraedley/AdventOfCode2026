# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.26)

set(CMAKE_CXX_STANDARD 23)

IF( WIN32 )
    set( WINDOWS_10 0X0A00 )
    add_definitions( -D_WIN32_WINNT=${WINDOWS_10} )
ENDIF()

if (MSVC)
  add_compile_definitions(NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()

project ("AdventOfCode2026")

function(add_aoc_day day_name)
    if( NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/${day_name}.h")
        message("Generating header for ${day_name}")
        file(GENERATE OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/${day_name}.h" CONTENT "#pragma once" )
    endif()
    
    if( NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/${day_name}.cpp")
        message("Generating source file for ${day_name}")
        file(GENERATE OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/${day_name}.cpp" CONTENT
"#include \"${day_name}.h\"
#include \"Utils.h\"

int main()
{
	return 0;
}
" )
    endif()

    add_executable(${day_name} "src/${day_name}/${day_name}.cpp" "src/${day_name}/${day_name}.h")
    
    target_link_libraries(${day_name} PUBLIC aoc_utils::Utils ctre::ctre Eigen3::Eigen)
    
    install(TARGETS ${day_name} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        )

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/input.txt")
        message("Copying input file for ${day_name}")
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/input.txt" "${CMAKE_CURRENT_BINARY_DIR}/${day_name}_input.txt" COPYONLY)
    else()
        message(STATUS "Input file not found: ${CMAKE_CURRENT_SOURCE_DIR}/src/${day_name}/input.txt" )
    endif()
endfunction()

find_package(ctre)
find_package(aoc_utils)
find_package(Eigen3)

add_aoc_day("Day01")
add_aoc_day("Day02")
add_aoc_day("Day03")
add_aoc_day("Day04")
add_aoc_day("Day05")
add_aoc_day("Day06")
add_aoc_day("Day07")
add_aoc_day("Day08")
add_aoc_day("Day09")
add_aoc_day("Day10")
add_aoc_day("Day11")
add_aoc_day("Day12")
