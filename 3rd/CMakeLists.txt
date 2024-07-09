cmake_minimum_required(VERSION 3.10)
if (POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()
project(node_fastdds_deps VERSION 1.0.0)

include(ExternalProject)

set(DEPS_SOURCE_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "package source dir")
set(DEPS_DOWNLOAD_DIR ${CMAKE_SOURCE_DIR}/pkg CACHE PATH "package tgz dir")

ExternalProject_Add(
    gflags
    URL https://github.com/gflags/gflags/archive/refs/tags/v2.2.2.tar.gz
    URL_MD5 1a865b93bacfa963201af3f75b7bd64c
    DOWNLOAD_NAME "gflags.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/gflags"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
)

ExternalProject_Add(
    glog
    URL https://github.com/google/glog/archive/refs/tags/v0.6.0.tar.gz
    URL_MD5 c98a6068bc9b8ad9cebaca625ca73aa2
    DOWNLOAD_NAME "glog.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/glog"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DWITH_PKGCONFIG=OFF
        -DWITH_GTEST=OFF
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_PREFIX_PATH=${CMAKE_INSTALL_PREFIX}
)
ExternalProject_Add_StepDependencies(glog install gflags)

ExternalProject_Add(
    jsoncpp
    URL https://github.com/open-source-parsers/jsoncpp/archive/refs/tags/1.9.5.tar.gz
    URL_MD5 d6c8c609f2162eff373db62b90a051c7
    DOWNLOAD_NAME "jsoncpp.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/jsoncpp"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DBUILD_STATIC_LIBS=OFF
        -DBUILD_OBJECT_LIBS=OFF
        -DCMAKE_BUILD_TYPE=Release
        -DJSONCPP_WITH_TESTS=OFF
        -DJSONCPP_WITH_POST_BUILD_UNITTEST=OFF
        -DJSONCPP_WITH_PKGCONFIG_SUPPORT=OFF
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
)

ExternalProject_Add(
    myframe
    URL https://github.com/lkpworkspace/myframe/archive/refs/tags/v0.9.3.tar.gz
    URL_MD5 adcb616a9c50b600d8fcc10dd01be0da
    DOWNLOAD_NAME "myframe.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/myframe"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DMYFRAME_USE_CV=ON
        -DMYFRAME_INSTALL_DEPS=OFF
        -DMYFRAME_GENERATE_EXAMPLE=OFF
        -DMYFRAME_GENERATE_TEST=OFF
        -DCMAKE_BUILD_TYPE=Release
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_PREFIX_PATH=${CMAKE_INSTALL_PREFIX}
)
ExternalProject_Add_StepDependencies(myframe install glog jsoncpp)

ExternalProject_Add(
    asio
    URL https://nchc.dl.sourceforge.net/project/asio/asio/1.30.2%20%28Stable%29/asio-1.30.2.tar.gz
    URL_MD5 c1643d3eddd45b210b760acc7ec25d59
    DOWNLOAD_NAME "asio.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/asio"
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    INSTALL_COMMAND ${CMAKE_COMMAND} -E
        copy_directory
        "${DEPS_SOURCE_DIR}/asio/include"
        "${CMAKE_INSTALL_PREFIX}/include"
)

ExternalProject_Add(
    tinyxml2
    URL https://github.com/leethomason/tinyxml2/archive/refs/tags/10.0.0.tar.gz
    URL_MD5 04de2fa311b2fa3b6875886122dc2333
    DOWNLOAD_NAME "tinyxml2.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/tinyxml2"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)

ExternalProject_Add(
    foonathan_memory_vendor
    URL https://github.com/eProsima/foonathan_memory_vendor/archive/refs/tags/v1.3.1.tar.gz
    URL_MD5 524a22328a83de41446ef7642d166527
    DOWNLOAD_NAME "foonathan_memory_vendor.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/foonathan_memory_vendor"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
)

ExternalProject_Add(
    Fast-CDR
    URL https://github.com/eProsima/Fast-CDR/archive/refs/tags/v2.2.1.tar.gz
    URL_MD5 6d6c4b98492c7ee671002ac3bfba0c33
    DOWNLOAD_NAME "Fast-CDR.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/Fast-CDR"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
)

ExternalProject_Add(
    Fast-DDS
    URL https://github.com/eProsima/Fast-DDS/archive/refs/tags/v2.13.5.tar.gz
    URL_MD5 06656c9b588356111872ce2ee1398339
    DOWNLOAD_NAME "Fast-DDS.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/Fast-DDS"
    UPDATE_COMMAND ""
    PATCH_COMMAND ""
    CMAKE_ARGS
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
        -DNO_TLS=ON
        -DSECURITY=OFF
        -DCOMPILE_EXAMPLES=ON
        -DINSTALL_EXAMPLES=ON
        -DINSTALL_TOOLS=ON
        -DAsio_INCLUDE_DIR=${CMAKE_INSTALL_PREFIX}/include
)
ExternalProject_Add_StepDependencies(Fast-DDS install Fast-CDR foonathan_memory_vendor asio tinyxml2)
