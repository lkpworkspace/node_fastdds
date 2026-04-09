cmake_minimum_required(VERSION 3.10)

if(WIN32)
  add_definitions(-DNOMINMAX)
endif(WIN32)

#### lib
FILE(GLOB SRCS "*.cpp" "*.cc" "*.cxx")
add_library(${PROJECT_NAME} SHARED
    ${SRCS}
)
target_link_libraries(${PROJECT_NAME}
    Threads::Threads
    myframe
    fastrtps
    fastcdr
)

#### export
include (GenerateExportHeader)
generate_export_header (${PROJECT_NAME}
  EXPORT_MACRO_NAME MYFRAME_SUBMODULE_EXPORT
  EXPORT_FILE_NAME "${CMAKE_CURRENT_SOURCE_DIR}/export.h"
)

#### install
install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
  ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/lib
  RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/bin
)
