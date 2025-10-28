
file(GLOB_RECURSE SOURCE_LIST "./*.cpp" "./*.c")
file(GLOB_RECURSE ASSET_LIST "./assets/*")

add_executable(app ${SOURCE_LIST} )
set (CMAKE_CXX_STANDARD 20)

target_link_libraries(app PRIVATE Engine)
target_compile_definitions(app PUBLIC 
    $<$<CONFIG:Debug>:
        DEBUG=1
    >
)

add_custom_command( 
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/assets.stamp
  COMMAND $(CMAKE_COMMAND) -E copy_directory
    $(CMAKE_SOURCE_DIR)/apps/assets
    $<TARGET_FILE_DIR:app>/assets
  COMMAND ${CMAKE_COMMAND} -E touch 
    $<TARGET_FILE_DIR:app>/assets.stamp
  DEPENDS ${SHADER_LIST}
  COMMENT "Copying assets" VERBATIM
)



add_custom_target(copy_assets ALL
  DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/assets.stamp
)

add_dependencies(app copy_assets)




