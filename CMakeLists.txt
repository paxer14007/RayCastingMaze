
cmake_minimum_required(VERSION 3.20)

project(RayCastingMaze)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
        ${CMAKE_SOURCE_DIR}/libraries/SDL2/include/SDL2
        ${CMAKE_SOURCE_DIR}/libraries/SDL2_image/include/SDL2
        ${CMAKE_SOURCE_DIR}/libraries/SDL2_ttf/include/SDL2

        ${CMAKE_SOURCE_DIR}
)

add_executable(RayCastingMaze
        main.cpp

        Settings/Settings.cpp
        Game/Game.cpp
        Maze/Maze.cpp
        Player/Player.cpp
        Raycasting/Raycasting.cpp
        Rendering/Rendering.cpp
        Menu/Menu.cpp
        Sprite/Sprite.cpp
        Enemy/Enemy.cpp
        Enemy/EnemyManager.cpp
        Enemy/EnemyAI.cpp



)

target_link_libraries(RayCastingMaze
        ${CMAKE_SOURCE_DIR}/libraries/SDL2/lib/libSDL2.a
        ${CMAKE_SOURCE_DIR}/libraries/SDL2_image/lib/libSDL2_image.a
        ${CMAKE_SOURCE_DIR}/libraries/SDL2_ttf/lib/libSDL2_ttf.a

        -lsetupapi
        -limm32
        -lversion
        -lcfgmgr32
        -lwinmm
        -lrpcrt4
)

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

add_custom_target(CopyAssets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "${CMAKE_BINARY_DIR}/assets"
        COMMENT "Copying assets..."
)

