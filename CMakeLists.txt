cmake_minimum_required(VERSION 3.5)
project(c-llrb-trees)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_INSTALL_RPATH $ORIGIN)

add_subdirectory(src)

add_dependencies(llrb_set_test llrb)
