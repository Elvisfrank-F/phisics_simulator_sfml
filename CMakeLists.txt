cmake_minimum_required(VERSION 3.10)
project(gravidade)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(TGUI REQUIRED)

add_executable(gravidade main.cpp)

target_link_libraries(gravidade
 sfml-graphics
  sfml-window 
  sfml-system
  TGUI::TGUI

  )
