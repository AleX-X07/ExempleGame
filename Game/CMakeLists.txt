file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.inl)

add_executable(Game ${GAME_SOURCES} ${GAME_HEADERS})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${GAME_SOURCES} ${GAME_HEADERS})

target_include_directories(Game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# EZ-Engine apporte SFML, ImGui, OpenGL et nlohmann json (dépendances PUBLIC)
target_link_libraries(Game PRIVATE EZ-Engine)

# Le debugger démarre dans Game/ : "../Assets/..." pointe vers ExempleGame/Assets
set_target_properties(Game PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})