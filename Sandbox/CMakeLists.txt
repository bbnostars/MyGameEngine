add_executable(Sandbox src/main.cpp)

target_link_libraries(Sandbox
  PRIVATE
    Engine
)

# Copy dll to the same directory as exe, so that exe can find dll on Windows
if(WIN32)
  add_custom_command(
      TARGET Sandbox POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:Sandbox> 
      $<TARGET_FILE_DIR:Sandbox>
      COMMAND_EXPAND_LISTS
)
# Copy resources folder to the same directory as exe
add_custom_command(
    TARGET Sandbox POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:Sandbox>/resources
)
endif()