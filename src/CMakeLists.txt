cmake_minimum_required(VERSION 3.10)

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

#### install
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION ${MYFRAME_INSTALL_LIB_DIR}
    ARCHIVE DESTINATION ${MYFRAME_INSTALL_LIB_DIR}
    RUNTIME DESTINATION ${MYFRAME_INSTALL_LIB_DIR}
)
