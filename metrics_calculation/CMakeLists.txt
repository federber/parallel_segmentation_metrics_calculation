cmake_minimum_required(VERSION 3.14)
project(SegmentationMetrics LANGUAGES CXX)

cmake_policy(SET CMP0135 NEW)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ZLIB REQUIRED)

# Ручная сборка libpng из исходников
include(ExternalProject)

set(LIBPNG_PREFIX ${CMAKE_BINARY_DIR}/libpng)
set(LIBPNG_INSTALL_DIR ${LIBPNG_PREFIX}/install)

ExternalProject_Add(libpng
    URL https://downloads.sourceforge.net/project/libpng/libpng16/1.6.40/libpng-1.6.40.tar.xz
    PREFIX ${LIBPNG_PREFIX}
    INSTALL_DIR ${LIBPNG_INSTALL_DIR}
    CONFIGURE_COMMAND
        <SOURCE_DIR>/configure
            --prefix=<INSTALL_DIR>
            --enable-static
            --disable-shared
            --with-zlib-prefix=/usr
    INSTALL_COMMAND make install
    BUILD_BYPRODUCTS
        ${LIBPNG_INSTALL_DIR}/lib/libpng16.a
)

file(MAKE_DIRECTORY ${LIBPNG_INSTALL_DIR}/include)

add_library(png_static STATIC IMPORTED)
set_target_properties(png_static PROPERTIES
    IMPORTED_LOCATION ${LIBPNG_INSTALL_DIR}/lib/libpng16.a
    INTERFACE_INCLUDE_DIRECTORIES ${LIBPNG_INSTALL_DIR}/include
    # libpng зависит от zlib
    INTERFACE_LINK_LIBRARIES ZLIB::ZLIB
)
add_dependencies(png_static libpng)

find_package(OpenMP REQUIRED)

file(GLOB SOURCES "src/*.cpp")
add_executable(seg_metrics ${SOURCES})

target_include_directories(seg_metrics PRIVATE include)

target_link_libraries(seg_metrics PRIVATE
    png_static
    OpenMP::OpenMP_CXX
)

target_link_libraries(seg_metrics PRIVATE m)
