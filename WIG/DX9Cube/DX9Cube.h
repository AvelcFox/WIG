#pragma once
#include "d3d9_mock.h"

// Define a custom vertex format for the cube
struct CUSTOMVERTEX {
    float x, y, z;      // Position
    unsigned int color; // Color
};

class DX9Cube {
public:
    DX9Cube();
    ~DX9Cube();

    // Initializes the D3D9 device and sets up geometry
    bool initialize(void* windowHandle);

    // Renders a single frame
    void render();

    // Cleans up resources
    void cleanup();

private:
    IDirect3D9* d3d9;
    IDirect3DDevice9* d3d9Device;
    IDirect3DVertexBuffer9* vertexBuffer;
    IDirect3DIndexBuffer9* indexBuffer;
    float rotationAngle;

    void setupCube();
    void setupMatrices();
};

// C-style interface for the iOS app to interact with the cube logic
extern "C" {
    DX9Cube* createCube();
    void destroyCube(DX9Cube* cube);
    bool initializeCube(DX9Cube* cube, void* windowHandle);
    void renderCube(DX9Cube* cube);
}
