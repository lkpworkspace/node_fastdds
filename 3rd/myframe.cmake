include(ExternalProject)
include(glog)
include(jsoncpp)

include_guard(GLOBAL)

set(myframe_VERSIONS
    "latest"
    "0.9.7" # bcc112cfedd678d76b8a33255d59bda1
    "0.9.6" # 2b4e0df7347b7b69a285725e21d39263
    "0.9.5" # 40573af4f923c67ad487c81441d8bdb2
    "0.9.4" # 98590205544be51708bf324c60ee6ae9
    "0.9.3" # adcb616a9c50b600d8fcc10dd01be0da
)
set(myframe_MD5_LIST
    ""
    "bcc112cfedd678d76b8a33255d59bda1"
    "2b4e0df7347b7b69a285725e21d39263"
    "40573af4f923c67ad487c81441d8bdb2"
    "98590205544be51708bf324c60ee6ae9"
    "adcb616a9c50b600d8fcc10dd01be0da"
)
set(myframe_VERSION "latest" CACHE STRING "Select a version from the supported list")
set_property(CACHE myframe_VERSION PROPERTY STRINGS ${myframe_VERSIONS})
list(FIND myframe_VERSIONS ${myframe_VERSION} myframe_VERSION_INDEX)
list(GET myframe_MD5_LIST ${myframe_VERSION_INDEX} myframe_MD5)

ExternalProject_Add(
    myframe
    # URL https://github.com/lkpworkspace/myframe/archive/refs/tags/v${myframe_VERSION}.tar.gz
    # URL_MD5 ${myframe_MD5}
    GIT_REPOSITORY https://github.com/lkpworkspace/myframe.git
    GIT_TAG dev
    DOWNLOAD_NAME "myframe-${myframe_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/myframe-${myframe_VERSION}"
    CMAKE_ARGS
        -DMYFRAME_USE_CV=ON
        -DMYFRAME_INSTALL_DEPS=OFF
        -DMYFRAME_GENERATE_EXAMPLE=OFF
        -DMYFRAME_GENERATE_TEST=OFF
        -DCMAKE_BUILD_TYPE=Release
        -DBUILD_SHARED_LIBS=ON
        -DCMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_PREFIX_PATH=${CMAKE_INSTALL_PREFIX}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
ExternalProject_Add_StepDependencies(myframe install glog jsoncpp)
