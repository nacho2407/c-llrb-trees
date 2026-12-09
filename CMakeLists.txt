cmake_minimum_required(VERSION 3.21)
project(c-llrb-trees VERSION 1.0.0 LANGUAGES C)

option(LLRB_BUILD_EXAMPLES "예시 빌드" ${PROJECT_IS_TOP_LEVEL})

add_subdirectory(src)

if(LLRB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
