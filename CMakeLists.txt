cmake_minimum_required(VERSION 3.10)
project(BuildingSimulation)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Building.cpp
    src/Floor.cpp
    src/Room.cpp
    src/Occupant.cpp
    src/EnergySystem.cpp
    src/SecuritySystem.cpp
    src/HVACSystem.cpp
    src/Renderer.cpp
    src/HeatMapRenderer.cpp
    src/DataExporter.cpp
    src/RealTimeMonitor.cpp
)

# Create executable
add_executable(building_simulation ${SOURCES})

# Compiler flags
if(MSVC)
    target_compile_options(building_simulation PRIVATE /W4)
else()
    target_compile_options(building_simulation PRIVATE -Wall -Wextra -Wpedantic -O3)
endif()

# Set output directory
set_target_properties(building_simulation PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Optional: Add debugging symbols
if(CMAKE_BUILD_TYPE MATCHES Debug)
    target_compile_options(building_simulation PRIVATE -g)
endif()

# Print build info
message(STATUS "Building ${CMAKE_PROJECT_NAME}")
message(STATUS "Source files: ${SOURCES}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
