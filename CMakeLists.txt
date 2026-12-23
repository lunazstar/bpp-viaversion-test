cmake_minimum_required(VERSION 3.20)
project(bpp_handshake_sniffer LANGUAGES C)

set(BPP_DIR "" CACHE PATH "Path to the patched BetrockPlusPlus checkout")
if(NOT BPP_DIR OR NOT EXISTS "${BPP_DIR}/include/addon_api.h")
  message(FATAL_ERROR "Set -DBPP_DIR=<patched BetrockPlusPlus checkout>")
endif()

file(STRINGS "${BPP_DIR}/include/addon_api.h" _ver REGEX "define ADDON_API_VERSION")
if(NOT _ver MATCHES "ADDON_API_VERSION 8")
  message(FATAL_ERROR "BPP_DIR is not patched (need ADDON_API_VERSION 8, found: ${_ver})")
endif()

add_library(sniff MODULE addons/sniff/sniff.c)
target_include_directories(sniff PRIVATE "${BPP_DIR}/include")
set_target_properties(sniff PROPERTIES
  PREFIX ""
  C_STANDARD 11
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/addons"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/addons")
if(NOT MSVC)
  target_compile_options(sniff PRIVATE -Wall -Wextra)
endif()
