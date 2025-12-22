add_library(DX9Cube STATIC
    DX9Cube.cpp
    DX9Cube.h
)

target_include_directories(DX9Cube PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
