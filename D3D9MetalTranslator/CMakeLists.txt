add_library(d3d9Metaltranslator STATIC
    d3d9Metaltranslator/D3D9Interfaces.cpp
    d3d9Metaltranslator/D3D9Interfaces.h
    d3d9Metaltranslator/MetalRenderer.mm
)

target_include_directories(d3d9Metaltranslator PUBLIC d3d9Metaltranslator)