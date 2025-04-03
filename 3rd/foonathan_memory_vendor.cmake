include(ExternalProject)

include_guard(GLOBAL)

set(foonathan_memory_vendor_VERSIONS
    "1.3.1" # 524a22328a83de41446ef7642d166527
)
set(foonathan_memory_vendor_MD5_LIST
    "524a22328a83de41446ef7642d166527"
)
set(foonathan_memory_vendor_VERSION "1.3.1" CACHE STRING "Select a version from the supported list")
set_property(CACHE foonathan_memory_vendor_VERSION PROPERTY STRINGS ${foonathan_memory_vendor_VERSIONS})
list(FIND foonathan_memory_vendor_VERSIONS ${foonathan_memory_vendor_VERSION} foonathan_memory_vendor_VERSION_INDEX)
list(GET foonathan_memory_vendor_MD5_LIST ${foonathan_memory_vendor_VERSION_INDEX} foonathan_memory_vendor_MD5)

ExternalProject_Add(
    foonathan_memory_vendor
    URL https://github.com/eProsima/foonathan_memory_vendor/archive/refs/tags/v${foonathan_memory_vendor_VERSION}.tar.gz
    URL_MD5 ${foonathan_memory_vendor_MD5}
    DOWNLOAD_NAME "foonathan_memory_vendor-${foonathan_memory_vendor_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/foonathan_memory_vendor-${foonathan_memory_vendor_VERSION}"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
