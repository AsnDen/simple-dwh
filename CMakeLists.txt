cmake_minimum_required(VERSION 3.10)

if(DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
    set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic" CACHE STRING "")
endif()

project(dwh LANGUAGES CXX)

file(GLOB SOURCES "src/*.cpp")
file(GLOB HEADERS "src/*.h")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(libpqxx CONFIG REQUIRED)

add_executable(dwh ${SOURCES} ${HEADERS})

target_compile_options(dwh PRIVATE
    "-fdiagnostics-color=always"
    "-pedantic-errors"
    "-Wall"
    "-Weffc++"
    "-Wextra"
    "-Wconversion"
    "-Wsign-conversion"
    "-Werror"
    $<$<CONFIG:Debug>:-ggdb>
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Release>:-DNDEBUG>
)

target_link_libraries(dwh PRIVATE libpqxx::pqxx)
target_include_directories(dwh PRIVATE include)
