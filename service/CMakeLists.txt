cmake_minimum_required(VERSION 3.10)

file(GLOB conf_files "*.json")
install(FILES
    ${conf_files}
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
    DESTINATION ${MYFRAME_INSTALL_SERVICE_DIR}
)