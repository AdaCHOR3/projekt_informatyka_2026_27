cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

message(VERBOSE "Executing patch step for sheenbidi")

block(SCOPE_FOR VARIABLES)

cmake_language(GET_MESSAGE_LOG_LEVEL _ep_step_log_level)
if(_ep_step_log_level MATCHES "VERBOSE|DEBUG|TRACE")
  set(_ep_step_maybe_command_echo COMMAND_ECHO STDOUT)
else()
  set(_ep_step_maybe_command_echo)
endif()
execute_process(
  WORKING_DIRECTORY "C:/Users/gawro/projekt_informatyka_2026_27/build/_deps/sheenbidi-src"
  COMMAND_ERROR_IS_FATAL LAST
  ${_ep_step_maybe_command_echo}
  COMMAND  [====[C:/Program Files/CMake/bin/cmake.exe]====] [====[-DSHEENBIDI_DIR=C:/Users/gawro/projekt_informatyka_2026_27/build/_deps/sheenbidi-src]====] [====[-P]====] [====[C:/Users/gawro/projekt_informatyka_2026_27/build/_deps/sfml-src/tools/sheenbidi/PatchSheenBidi.cmake]====]
)

endblock()
