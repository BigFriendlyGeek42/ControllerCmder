add_executable(main main.cpp)

include_directories("${PROJECT_SOURCE_DIR}/include")

target_link_libraries(main "${PROJECT_SOURCE_DIR}/lib/libglfw3.a" )
