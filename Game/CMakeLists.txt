file(GLOB_RECURSE GAME_FILES CONFIGURE_DEPENDS
    "src/*.cpp" "src/*.h" "src/*.hpp" "src/*.inl"
    "include/*.h" "include/*.hpp" "include/*.inl"
)

add_executable(ExempleGame ${GAME_FILES})

target_include_directories(ExempleGame PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(ExempleGame PRIVATE EZEngine)

# Le jeu se lance depuis Game (la ou se trouve imgui.ini)
set_target_properties(ExempleGame PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${GAME_FILES})
