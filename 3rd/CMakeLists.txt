cmake_minimum_required(VERSION 3.10)
# Allow the user to specify the MSVC runtime
if (POLICY CMP0091) # >= 3.15
  cmake_policy(SET CMP0091 NEW)
endif()
# Disable DOWNLOAD_EXTRACT_TIMESTAMP warning
if (POLICY CMP0135) # >= 3.24
  cmake_policy(SET CMP0135 OLD)
endif()
project(node_fastdds_deps VERSION 1.0.0)

set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR})

set(DEPS_SOURCE_DIR ${CMAKE_BINARY_DIR}/src CACHE PATH "package source dir")
set(DEPS_DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/pkg CACHE PATH "package tgz dir")

include(Fast-DDS)
include(myframe)
