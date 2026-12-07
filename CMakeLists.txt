cmake_minimum_required(VERSION 3.5)
project(c-llrb-trees)

option(LLRB_BUILD_EXAMPLES "예시 빌드" ON)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_INSTALL_RPATH $ORIGIN)

add_subdirectory(src)

if(LLRB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
