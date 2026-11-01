cmake_minimum_required(VERSION 3.10)
project(RobotBattleGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra -Wpedantic")

file(GLOB_RECURSE SOURCES "source/core/*.cpp")
file(GLOB_RECURSE HEADERS "include/core/*.hpp")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_include_directories(${PROJECT_NAME} PRIVATE include)