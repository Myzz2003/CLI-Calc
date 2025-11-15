cmake_minimum_required(VERSION 3.10)

project(clicalc VERSION 1.0 LANGUAGES CXX)

# Use a modern C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Make sure compile commands are available for tools (e.g. clang-tidy)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Collect source and header files from ./src
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
		${CMAKE_SOURCE_DIR}/src/*.cc
		${CMAKE_SOURCE_DIR}/src/*.c
)
file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
		${CMAKE_SOURCE_DIR}/src/*.hpp
		${CMAKE_SOURCE_DIR}/src/*.h
)

# Create executable from discovered sources
add_executable(clicalc ${PROJECT_SOURCES})

# Public include directories
target_include_directories(clicalc PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Compiler warnings (reasonable defaults)
if(MSVC)
	target_compile_options(clicalc PRIVATE /W4 /permissive-)
else()
	target_compile_options(clicalc PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# Installation rules
install(TARGETS clicalc RUNTIME DESTINATION bin)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/src/ DESTINATION include FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h")

# Helpful user options
option(BUILD_TESTING "Build unit tests (if any)" OFF)

# Print a summary when configuring
message(STATUS "Project: ${PROJECT_NAME} ${PROJECT_VERSION}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Found ${PROJECT_SOURCES} source files")

# Post build: move the executable to a 'bin' directory
set_target_properties(clicalc PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)