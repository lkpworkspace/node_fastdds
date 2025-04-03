include(ExternalProject)
include(Fast-CDR)
include(foonathan_memory_vendor)
include(asio)
include(tinyxml2)

include_guard(GLOBAL)

set(Fast-DDS_VERSIONS
    "2.14.3" # 002eb4d5e85341f08092bdcd9930db1a
    "2.13.5" # 06656c9b588356111872ce2ee1398339
)
set(Fast-DDS_MD5_LIST
    "002eb4d5e85341f08092bdcd9930db1a"
    "06656c9b588356111872ce2ee1398339"
)
set(Fast-DDS_VERSION "2.14.3" CACHE STRING "Select a version from the supported list")
set_property(CACHE Fast-DDS_VERSION PROPERTY STRINGS ${Fast-DDS_VERSIONS})
list(FIND Fast-DDS_VERSIONS ${Fast-DDS_VERSION} Fast-DDS_VERSION_INDEX)
list(GET Fast-DDS_MD5_LIST ${Fast-DDS_VERSION_INDEX} Fast-DDS_MD5)

ExternalProject_Add(
    Fast-DDS
    URL https://github.com/eProsima/Fast-DDS/archive/refs/tags/v${Fast-DDS_VERSION}.tar.gz
    URL_MD5 ${Fast-DDS_MD5}
    DOWNLOAD_NAME "Fast-DDS-${Fast-DDS_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/Fast-DDS-${Fast-DDS_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
        -DNO_TLS=ON
        -DSECURITY=OFF
        -DAsio_INCLUDE_DIR=${CMAKE_INSTALL_PREFIX}/include
)
ExternalProject_Add_StepDependencies(Fast-DDS install Fast-CDR foonathan_memory_vendor asio tinyxml2)

# -DCOMPILE_EXAMPLES=ON
# -DINSTALL_EXAMPLES=ON
# -DINSTALL_TOOLS=ON
