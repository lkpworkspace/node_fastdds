include(ExternalProject)

include_guard(GLOBAL)

set(Fast-CDR_VERSIONS
    "2.2.2" # 8114de5545b6d90ce95c3bfef2b8a7e3
    "2.2.1" # 6d6c4b98492c7ee671002ac3bfba0c33
)
set(Fast-CDR_MD5_LIST
    "8114de5545b6d90ce95c3bfef2b8a7e3"
    "6d6c4b98492c7ee671002ac3bfba0c33"
)
set(Fast-CDR_VERSION "2.2.2" CACHE STRING "Select a version from the supported list")
set_property(CACHE Fast-CDR_VERSION PROPERTY STRINGS ${Fast-CDR_VERSIONS})
list(FIND Fast-CDR_VERSIONS ${Fast-CDR_VERSION} Fast-CDR_VERSION_INDEX)
list(GET Fast-CDR_MD5_LIST ${Fast-CDR_VERSION_INDEX} Fast-CDR_MD5)

ExternalProject_Add(
    Fast-CDR
    URL https://github.com/eProsima/Fast-CDR/archive/refs/tags/v${Fast-CDR_VERSION}.tar.gz
    URL_MD5 ${Fast-CDR_MD5}
    DOWNLOAD_NAME "Fast-CDR-${Fast-CDR_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/Fast-CDR-${Fast-CDR_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)