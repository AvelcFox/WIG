add_library(DX9Cube STATIC
    DX9Cube/main.cpp
    DX9Cube/CubeRenderer.cpp
    DX9Cube/CubeRenderer.h
)

target_include_directories(DX9Cube PUBLIC DX9Cube)