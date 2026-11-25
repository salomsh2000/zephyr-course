cmake_minimum_required(VERSION 3.20.0)

list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
find_package(Zephyr REQUIRED)
project(my_zephyr_app)
target_sources(app PRIVATE src/main.cpp)
if(CONFIG_BOARD_MY_CUSTOM_BOARD)
  target_sources(app PRIVATE boards/my_custom_board/board.c)
endif()
