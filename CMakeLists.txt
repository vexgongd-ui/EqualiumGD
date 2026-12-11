cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(Equalium VERSION 0.1.0)

# ON  : hook CCDirector::drawScene -> wall + thread-CPU + optional GPU timing.
# OFF : no hook; a scheduled node samples wall frame time + draw counter only.
option(EQUALIUM_DIRECTOR_HOOK "Hook CCDirector::drawScene for CPU/GPU timing" ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE src)
if (EQUALIUM_DIRECTOR_HOOK)
    target_compile_definitions(${PROJECT_NAME} PRIVATE EQUALIUM_DIRECTOR_HOOK=1)
endif()

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Define the GEODE_SDK environment variable (SDK v5.11.2).")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})
