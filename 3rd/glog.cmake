include(ExternalProject)
include(gflags)

include_guard(GLOBAL)

set(glog_VERSIONS
    "0.6.0" # c98a6068bc9b8ad9cebaca625ca73aa2
    "0.4.0" # 0daea8785e6df922d7887755c3d100d0
)
set(glog_MD5_LIST
    "c98a6068bc9b8ad9cebaca625ca73aa2"
    "0daea8785e6df922d7887755c3d100d0"
)
set(glog_VERSION "0.6.0" CACHE STRING "Select a version from the supported list")
set_property(CACHE glog_VERSION PROPERTY STRINGS ${glog_VERSIONS})
list(FIND glog_VERSIONS ${glog_VERSION} glog_VERSION_INDEX)
list(GET glog_MD5_LIST ${glog_VERSION_INDEX} glog_MD5)

ExternalProject_Add(
    glog
    URL https://github.com/google/glog/archive/refs/tags/v${glog_VERSION}.tar.gz
    URL_MD5 ${glog_MD5}
    DOWNLOAD_NAME "glog-${glog_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/glog-${glog_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DWITH_PKGCONFIG=OFF
        -DWITH_GTEST=OFF
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_PREFIX_PATH=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
ExternalProject_Add_StepDependencies(glog install gflags)
