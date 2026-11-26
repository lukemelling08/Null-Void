cmake_minimum_required(VERSION 4.4)
project(NullAndVoid C)

set(CMAKE_C_STANDARD 17)

set(CURSES_NEED_WIDE TRUE)
find_package(Curses REQUIRED)

add_executable(NullAndVoid main.c
        game.c
        game.h
        ui.c
        ui.h)

target_include_directories(NullAndVoid PRIVATE ${CURSES_INCLUDE_DIRS})
target_link_libraries(NullAndVoid ${CURSES_LIBRARIES} m)