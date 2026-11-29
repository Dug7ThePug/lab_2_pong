cmake_minimum_required(VERSION 3.11)
project(setup)

# Require modern C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####

# Main output directory
set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")

# Output all DLLs from all libs into main build folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### Add External Dependencies ####

add_subdirectory("lib/SFML")
set(SFML_INCS "lib/SFML/include")
link_directories("${CMAKE_BINARY_DIR}/lib/SFML/lib")

#### Practical 2 ####

add_executable(lab_2 main.cpp)
target_include_directories(lab_2 PRIVATE ${SFML_INCS})
target_link_libraries(lab_2 sfml-graphics)

#### Copy Runtime Resources ####

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${PROJECT_SOURCE_DIR}/resources"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources"
)

add_dependencies(lab_2 copy_resources)