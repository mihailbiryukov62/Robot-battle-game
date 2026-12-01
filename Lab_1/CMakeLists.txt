cmake_minimum_required(VERSION 3.10)
project(RobotBattleGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra -Wpedantic")

file(GLOB_RECURSE SOURCES "source/**/*.cpp")
file(GLOB_RECURSE HEADERS "include/**/*.hpp")

set(GAME_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/source/core/main.cpp")
list(REMOVE_ITEM SOURCES "${GAME_MAIN}")

add_library(robot_game_core STATIC ${SOURCES} ${HEADERS})
target_include_directories(robot_game_core PUBLIC include)

add_executable(${PROJECT_NAME} "${GAME_MAIN}")
target_link_libraries(${PROJECT_NAME} PRIVATE robot_game_core)

include(CTest)
if(BUILD_TESTING)
    function(add_method_tests class_name method_name)
        set(target "${class_name}_${method_name}_tests")

        add_executable(${target} "tests/${class_name}/${method_name}.cpp")
        target_link_libraries(${target} PRIVATE robot_game_core)

        foreach(scenario IN LISTS ARGN)
            add_test(
                NAME "${class_name}.${method_name}.${scenario}"
                COMMAND ${target} "${scenario}"
            )
        endforeach()
    endfunction()

    add_method_tests(Field addRobot
        occupied_cell
        nullptr
        out_of_bounds
        impassable_cell
    )
endif()