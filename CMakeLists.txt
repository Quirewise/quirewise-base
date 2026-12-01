cmake_minimum_required(VERSION 3.21)
project(QuirewiseBase VERSION 0.8.0 LANGUAGES C)

# Foundation package absorbed from the restored v0.3 runtime, compression,
# crypto and charset libraries. Public names are qwbase_*; there is no
# prefix step and no dependency on an external install tree.

include(GNUInstallDirs)
include(CTest)

option(QUIREWISE_BUILD_SHARED "Build as a shared library" OFF)
set(QW_LIBRARY_TYPE STATIC)
if(QUIREWISE_BUILD_SHARED)
    set(QW_LIBRARY_TYPE SHARED)
endif()

file(GLOB_RECURSE QW_BASE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/v03/*.c)
file(GLOB QW_BASE_FIRST_PARTY CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)
list(APPEND QW_BASE_SOURCES ${QW_BASE_FIRST_PARTY})

add_library(quirewise_base ${QW_LIBRARY_TYPE} ${QW_BASE_SOURCES})
add_library(Quirewise::Base ALIAS quirewise_base)
set_target_properties(quirewise_base PROPERTIES
    EXPORT_NAME Base
    OUTPUT_NAME quirewise_base
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON)
target_compile_features(quirewise_base PUBLIC c_std_11)
target_include_directories(quirewise_base
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/compression/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/compression/src/internal"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/charset/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/crypto/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/jp2")

install(TARGETS quirewise_base EXPORT QuirewiseBaseTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT QuirewiseBaseTargets
    NAMESPACE Quirewise::
    FILE QuirewiseBaseTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseBase)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/QuirewiseBaseConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseBaseConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseBase)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseBaseConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseBaseConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseBaseConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseBase)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

