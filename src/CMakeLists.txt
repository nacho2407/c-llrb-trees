add_library(nset SHARED ${PROJECT_SOURCE_DIR}/include/llrb/set.h set.c)
target_include_directories(nset PUBLIC ${PROJECT_SOURCE_DIR}/include)

install(TARGETS nset
    RUNTIME DESTINATION ${CMAKE_SOURCE_DIR}/bin
    LIBRARY DESTINATION ${CMAKE_SOURCE_DIR}/lib
    ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/lib
)
