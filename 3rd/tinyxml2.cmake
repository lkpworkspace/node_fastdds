include(ExternalProject)

include_guard(GLOBAL)

set(tinyxml2_VERSIONS
    "10.0.0" # 04de2fa311b2fa3b6875886122dc2333
    "8.0.0" # 5dc535c8b34ee621fe2128f072d275b5
)
set(tinyxml2_MD5_LIST
    "04de2fa311b2fa3b6875886122dc2333"
    "5dc535c8b34ee621fe2128f072d275b5"
)
set(tinyxml2_VERSION "8.0.0" CACHE STRING "Select a version from the supported list")
set_property(CACHE tinyxml2_VERSION PROPERTY STRINGS ${tinyxml2_VERSIONS})
list(FIND tinyxml2_VERSIONS ${tinyxml2_VERSION} tinyxml2_VERSION_INDEX)
list(GET tinyxml2_MD5_LIST ${tinyxml2_VERSION_INDEX} tinyxml2_MD5)

ExternalProject_Add(
    tinyxml2
    URL https://github.com/leethomason/tinyxml2/archive/refs/tags/${tinyxml2_VERSION}.tar.gz
    URL_MD5 ${tinyxml2_MD5}
    DOWNLOAD_NAME "tinyxml2-${tinyxml2_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/tinyxml2-${tinyxml2_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=OFF
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
