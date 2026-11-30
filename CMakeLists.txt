cmake_minimum_required(VERSION 3.10)
project(WrathLands CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(wrathlands
    main.cpp
    Enemy.cpp
    GameSystem.cpp
    Level.cpp
    Player.cpp
)

# The game loads level1.wl / level2.wl from the working directory,
# so copy them next to the built binary.
foreach(level level1.wl level2.wl)
    add_custom_command(TARGET wrathlands POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/${level}
            $<TARGET_FILE_DIR:wrathlands>/${level})
endforeach()
