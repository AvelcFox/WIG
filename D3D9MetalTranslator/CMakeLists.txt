add_library(D3D9MetalTranslator STATIC
    D3D9MetalTranslator.cpp
    D3D9MetalTranslator.h
)

target_include_directories(D3D9MetalTranslator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
