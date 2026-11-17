add_library(llrb SHARED ${PROJECT_SOURCE_DIR}/include/llrb/set.h set.c)
target_include_directories(llrb PUBLIC ${PROJECT_SOURCE_DIR}/include)

install(TARGETS llrb
    RUNTIME DESTINATION ${CMAKE_SOURCE_DIR}/bin
    LIBRARY DESTINATION ${CMAKE_SOURCE_DIR}/lib
    ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/lib
)
