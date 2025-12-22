add_library(DX9Cube STATIC
    main.cpp
    CubeRenderer.cpp
    CubeRenderer.h
)

target_include_directories(DX9Cube PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
