cmake_minimum_required(VERSION 3.10)

set(PROJ_NAME "cmds_interpreter")
project(${PROJ_NAME} CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -pedantic)

find_package(XercesC 3.2.0 REQUIRED)

add_subdirectory(plugin)

include_directories(${PROJECT_SOURCE_DIR}/inc)
add_executable(${PROJ_NAME}
  src/main.cpp
  src/LibInterface.cpp
  src/Set4LibInterfaces.cpp
  src/Set4GeomObjects.cpp
  src/ProgramInterpreter.cpp
  src/GeomObject.cpp
  src/ComChannel.cpp
  src/xmlinterp.cpp
  )

# target_link_libraries(${PROJ_NAME} ${CMAKE_DL_LIBS} XercesC:XercesC)
target_link_libraries(${PROJECT_NAME} xerces-c)

target_compile_definitions(${PROJ_NAME} PRIVATE
  DEFAULT_CMD_DIR="${PROJECT_SOURCE_DIR}")

# Program szuka wtyczek w podkatalogu "plugin" lezacym obok pliku wykonywalnego
# (niezaleznie od biezacego katalogu roboczego).
set_target_properties(${PROJ_NAME} PROPERTIES
  BUILD_RPATH "\$ORIGIN/plugin"
  BUILD_WITH_INSTALL_RPATH OFF
  ENABLE_EXPORTS ON)

add_dependencies(${PROJ_NAME} Interp4Move Interp4Rotate Interp4Set Interp4Pause)

# configure_file(${PROJECT_SOURCE_DIR}/opis_dzialan_1.cmd
#                ${CMAKE_BINARY_DIR}/opis_dzialan_1.cmd COPYONLY)
# file(COPY ${PROJECT_SOURCE_DIR}/examples DESTINATION ${CMAKE_BINARY_DIR})

add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E create_symlink ${PROJECT_SOURCE_DIR}/config config
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo " Utworzony zostal program:  ${PROJ_NAME}"
    COMMAND ${CMAKE_COMMAND} -E echo ""
  )
