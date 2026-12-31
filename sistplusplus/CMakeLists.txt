
cmake_minimum_required(VERSION 4.2.3)

project(sistplusplus LANGUAGES CXX)

# ============================================================
# Project Configuration
# ============================================================

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# ============================================================
# External Dependencies
# ============================================================

include(FetchContent)

# Add external libraries here


# ============================================================
# Include Directories
# ============================================================

# Add public header directories here


# ============================================================
# Source Files
# ============================================================

# Add implementation files here


# ============================================================
# Main Application
# ============================================================

add_executable(sistplusplus main.cc)

target_include_directories(sistplusplus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# ============================================================
# Linking
# ============================================================

# Link external libraries and internal targets here


# ============================================================
# Testing
# ============================================================

# Add GoogleTest and test configuration here
