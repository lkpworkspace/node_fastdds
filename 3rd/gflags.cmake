include(ExternalProject)

include_guard(GLOBAL)

set(gflags_VERSIONS
    "2.2.2" # 1a865b93bacfa963201af3f75b7bd64c
    "2.2.0" # b99048d9ab82d8c56e876fb1456c285e
)
set(gflags_MD5_LIST
    "1a865b93bacfa963201af3f75b7bd64c"
    "b99048d9ab82d8c56e876fb1456c285e"
)
set(gflags_VERSION "2.2.2" CACHE STRING "Select a version from the supported list")
set_property(CACHE gflags_VERSION PROPERTY STRINGS ${gflags_VERSIONS})
list(FIND gflags_VERSIONS ${gflags_VERSION} gflags_VERSION_INDEX)
list(GET gflags_MD5_LIST ${gflags_VERSION_INDEX} gflags_MD5)

ExternalProject_Add(
    gflags
    URL https://github.com/gflags/gflags/archive/refs/tags/v${gflags_VERSION}.tar.gz
    URL_MD5 ${gflags_MD5}
    DOWNLOAD_NAME "gflags-${gflags_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/gflags-${gflags_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
