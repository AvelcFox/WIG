add_library(D3D9MetalTranslator STATIC
    D3D9Interfaces.cpp
    D3D9Interfaces.h
    MetalRenderer.mm
)

target_include_directories(D3D9MetalTranslator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
