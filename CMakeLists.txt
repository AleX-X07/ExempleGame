cmake_minimum_required(VERSION 3.26)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

project(ExempleGame CXX)

add_subdirectory(EZ-Engine)
add_subdirectory(Game)

# F5 lance Game (et non ALL_BUILD) sous Visual Studio
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Game)