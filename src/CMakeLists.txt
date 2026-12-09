include(GNUInstallDirs)

add_library(llrb
    ${PROJECT_SOURCE_DIR}/include/llrb/map.h
    ${PROJECT_SOURCE_DIR}/include/llrb/set.h
    ${PROJECT_SOURCE_DIR}/include/llrb/tree.h
    set.c
    tree.c
)
add_library(llrb::llrb ALIAS llrb)

target_include_directories(llrb PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(llrb PUBLIC c_std_99)

# 공유 라이브러리로 빌드할 때 Windows에서도 모든 함수를 내보냄
set_target_properties(llrb PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

install(TARGETS llrb)
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/llrb TYPE INCLUDE)
