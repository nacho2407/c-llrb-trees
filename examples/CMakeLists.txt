add_executable(map_example map_example.c)
target_link_libraries(map_example PRIVATE llrb)

add_executable(set_example set_example.c)
target_link_libraries(set_example PRIVATE llrb)
