# ------------------------------------------------------------------------------
# 使用示例:
# find_package(jsoncpp REQUIRED)
# add_executable(main main.cpp)
# target_link_libraries(main PRIVATE
#   JsonCpp::JsonCpp
# )
# ------------------------------------------------------------------------------
include(ExternalProject)

include_guard(GLOBAL)

set(jsoncpp_VERSIONS
    "1.9.5" # d6c8c609f2162eff373db62b90a051c7
)
set(jsoncpp_MD5_LIST
    "d6c8c609f2162eff373db62b90a051c7"
)
set(jsoncpp_VERSION "1.9.5" CACHE STRING "Select a version from the supported list")
set_property(CACHE jsoncpp_VERSION PROPERTY STRINGS ${jsoncpp_VERSIONS})
list(FIND jsoncpp_VERSIONS ${jsoncpp_VERSION} jsoncpp_VERSION_INDEX)
list(GET jsoncpp_MD5_LIST ${jsoncpp_VERSION_INDEX} jsoncpp_MD5)

ExternalProject_Add(
    jsoncpp
    URL https://github.com/open-source-parsers/jsoncpp/archive/refs/tags/${jsoncpp_VERSION}.tar.gz
    URL_MD5 ${jsoncpp_MD5}
    DOWNLOAD_NAME "jsoncpp-${jsoncpp_VERSION}.tar.gz"
    PREFIX ${CMAKE_BINARY_DIR}
    DOWNLOAD_DIR ${DEPS_DOWNLOAD_DIR}
    SOURCE_DIR "${DEPS_SOURCE_DIR}/jsoncpp-${jsoncpp_VERSION}"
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
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
)
