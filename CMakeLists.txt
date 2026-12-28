cmake_minimum_required(VERSION 3.26)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

project(ExempleGame CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# L'ordre compte : le moteur d'abord, puis le jeu
add_subdirectory(EZ-Engine)
add_subdirectory(Game)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ExempleGame)

set_target_properties(EZEngine PROPERTIES FOLDER "1-Engine")
set_target_properties(ExempleGame PROPERTIES FOLDER "2-Game")