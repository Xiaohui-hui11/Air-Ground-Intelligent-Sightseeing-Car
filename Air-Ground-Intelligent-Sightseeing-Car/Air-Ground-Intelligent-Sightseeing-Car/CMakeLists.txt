cmake_minimum_required(VERSION 3.12)

project(AirGroundIntelligentSightseeingCar C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB PROJECT_SOURCES src/*.c)

add_executable(air_ground_demo ${PROJECT_SOURCES})

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(air_ground_demo PRIVATE -Wall -Wextra)
endif()

target_link_libraries(air_ground_demo m)
