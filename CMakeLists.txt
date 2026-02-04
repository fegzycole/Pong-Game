cmake_minimum_required(VERSION 3.11.3)

project(Pong)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compiler warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Find SDL2
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

# Find SDL2_ttf for text rendering using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)
include_directories(${SDL2_TTF_INCLUDE_DIRS})

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# Collect all source files
file(GLOB SOURCES "src/*.cpp")

# Create executable
add_executable(pong ${SOURCES})

# Link SDL2 libraries
target_link_libraries(pong ${SDL2_LIBRARIES} ${SDL2_TTF_LINK_LIBRARIES})

# Install target
install(TARGETS pong DESTINATION bin)
