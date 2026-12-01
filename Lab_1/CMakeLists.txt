
cmake_minimum_required(VERSION 3.16)

project(RobotBattleGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Все исходные файлы проекта
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

set(GAME_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/source/core/main.cpp")

list(REMOVE_ITEM SOURCES "${GAME_MAIN}")

add_library(robot_game_core STATIC ${SOURCES} ${HEADERS})

target_include_directories(robot_game_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(${PROJECT_NAME} "${GAME_MAIN}")

target_link_libraries(${PROJECT_NAME} PRIVATE robot_game_core)

# Предупреждения компилятора
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(robot_game_core PRIVATE
        -Wall -Wextra -Wpedantic
    )

    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()
