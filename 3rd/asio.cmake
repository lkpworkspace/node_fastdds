include(ExternalProject)

include_guard(GLOBAL)

set(asio_VERSIONS
    "1-30-2" # 5ae7dc2b2ee13bc49144f2f867eab15c
    "1-18-1" # 41543b58e89fdd1b2134c94eed7763b4
)
set(asio_MD5_LIST
    "5ae7dc2b2ee13bc49144f2f867eab15c"
    "41543b58e89fdd1b2134c94eed7763b4"
)
set(asio_VERSION "1-18-1" CACHE STRING "Select a version from the supported list")
set_property(CACHE asio_VERSION PROPERTY STRINGS ${asio_VERSIONS})
list(FIND asio_VERSIONS ${asio_VERSION} asio_VERSION_INDEX)
list(GET asio_MD5_LIST ${asio_VERSION_INDEX} asio_MD5)

ExternalProject_Add(
    asio
    URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-${asio_VERSION}.tar.gz
    URL_MD5 ${asio_MD5}
    DOWNLOAD_NAME "asio-${asio_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/asio-${asio_VERSION}"
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    INSTALL_COMMAND ${CMAKE_COMMAND} -E
        copy_directory
        "${DEPS_SOURCE_DIR}/asio-${asio_VERSION}/asio/include"
        "${CMAKE_INSTALL_PREFIX}/include"
)
# host_cpu = aarch64
# host_os = linux-gnu
# host_vendor = xx
# eg: --host=aarch64-xx-linux-gnu

#    CONFIGURE_COMMAND
#        cd ${CMAKE_BINARY_DIR}/${DEPS_SOURCE_DIR}/asio &&
#        ./configure --prefix=${CMAKE_INSTALL_PREFIX} --host=${CMAKE_CXX_COMPILER_TARGET}
#    BUILD_COMMAND
#        cd ${CMAKE_BINARY_DIR}/${DEPS_SOURCE_DIR}/asio &&
#        make -j install

# URL https://nchc.dl.sourceforge.net/project/asio/asio/1.30.2%20%28Stable%29/asio-1.30.2.tar.gz