cmake_minimum_required(VERSION 3.10)
project(yate-callerlookup)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Yate using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(YATE REQUIRED IMPORTED_TARGET yate)

# Find libcurl
find_package(CURL REQUIRED)

# Build the module
add_library(callerlookup MODULE src/callerlookup.cpp)
target_link_libraries(callerlookup PkgConfig::YATE CURL::libcurl)
set_target_properties(callerlookup PROPERTIES PREFIX "" SUFFIX ".yate")

# Installation
install(TARGETS callerlookup DESTINATION ${YATE_LIBDIR}/yate)
install(FILES contrib/callerlookup.conf.sample DESTINATION ${CMAKE_INSTALL_PREFIX}/etc/yate)

message(STATUS "Yate module directory: ${YATE_LIBDIR}/yate")
message(STATUS "Config directory: ${CMAKE_INSTALL_PREFIX}/etc/yate")
