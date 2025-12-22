#include "DX9Cube.h"
#include <stdexcept>
#include <vector>
#include <cstring>
#include <cmath> // For sinf and cosf

// D3DCOLORVALUE is just a float RGBA struct, simplified here as a 32-bit integer
#define D3DCOLOR_ARGB(a, r, g, b) ((unsigned int)((((a)&0xff)<<24)|(((r)&0xff)<<16)|(((g)&0xff)<<8)|((b)&0xff)))
#define D3DCLEAR_TARGET 0x00000001l
#define D3DPT_TRIANGLELIST 4

// --- C-style Interface Implementation ---

DX9Cube* createCube() {
    return new DX9Cube();
}

void destroyCube(DX9Cube* cube) {
    if (cube) {
        delete cube;
    }
}

bool initializeCube(DX9Cube* cube, void* windowHandle) {
    if (!cube) return false;
    return cube->initialize(windowHandle);
}

void renderCube(DX9Cube* cube) {
    if (cube) {
        cube->render();
    }
}

// --- DX9Cube Class Implementation ---

DX9Cube::DX9Cube() : d3d9(nullptr), d3d9Device(nullptr), vertexBuffer(nullptr), indexBuffer(nullptr), rotationAngle(0.0f) {}

DX9Cube::~DX9Cube() {
    cleanup();
}

bool DX9Cube::initialize(void* windowHandle) {
    d3d9 = Direct3DCreate9(0);
    if (!d3d9) return false;

    D3DPRESENT_PARAMETERS d3dpp = {};
    d3dpp.hDeviceWindow = windowHandle;
    d3dpp.BackBufferWidth = 800;
    d3dpp.BackBufferHeight = 600;

    if (d3d9->CreateDevice(0, 0, windowHandle, 0, &d3dpp, &d3d9Device) != 0) {
        return false;
    }

    setupCube();

    return true;
}

void DX9Cube::setupCube() {
    // 1. Define cube geometry
    CUSTOMVERTEX vertices[] = {
        { -1.0f, -1.0f, -1.0f, D3DCOLOR_ARGB(255, 255, 0, 0) },
        {  1.0f, -1.0f, -1.0f, D3DCOLOR_ARGB(255, 0, 255, 0) },
        {  1.0f,  1.0f, -1.0f, D3DCOLOR_ARGB(255, 0, 0, 255) },
        { -1.0f,  1.0f, -1.0f, D3DCOLOR_ARGB(255, 255, 255, 0) },
        { -1.0f, -1.0f,  1.0f, D3DCOLOR_ARGB(255, 0, 255, 255) },
        {  1.0f, -1.0f,  1.0f, D3DCOLOR_ARGB(255, 255, 0, 255) },
        {  1.0f,  1.0f,  1.0f, D3DCOLOR_ARGB(255, 255, 255, 255) },
        { -1.0f,  1.0f,  1.0f, D3DCOLOR_ARGB(255, 128, 128, 128) },
    };

    short indices[] = {
        0, 1, 2, 2, 3, 0, 4, 5, 6, 6, 7, 4,
        0, 3, 7, 7, 4, 0, 1, 5, 6, 6, 2, 1,
        3, 2, 6, 6, 7, 3, 0, 1, 5, 5, 4, 0
    };

    // 2. Create and fill vertex buffer
    d3d9Device->CreateVertexBuffer(sizeof(vertices), 0, 0, 0, &vertexBuffer, nullptr);
    void* pV;
    vertexBuffer->Lock(0, sizeof(vertices), &pV, 0);
    memcpy(pV, vertices, sizeof(vertices));
    vertexBuffer->Unlock();

    // 3. Create and fill index buffer
    d3d9Device->CreateIndexBuffer(sizeof(indices), 0, 0, 0, &indexBuffer, nullptr);
    void* pI;
    indexBuffer->Lock(0, sizeof(indices), &pI, 0);
    memcpy(pI, indices, sizeof(indices));
    indexBuffer->Unlock();
}

void DX9Cube::setupMatrices() {
    rotationAngle += 0.01f; // Increment rotation angle
    if (rotationAngle > 2.0f * 3.14159f) rotationAngle -= 2.0f * 3.14159f;

    float s = sinf(rotationAngle);
    float c = cosf(rotationAngle);

    D3DMATRIX rotationMatrix = {
        c,  0, -s,  0,
        0,  1,  0,  0,
        s,  0,  c,  0,
        0,  0,  0,  1
    };

    d3d9Device->SetTransform(D3DTS_WORLD, &rotationMatrix);
}

void DX9Cube::render() {
    if (!d3d9Device) return;

    setupMatrices(); // Update and set the transformation matrix

    d3d9Device->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_ARGB(255, 0, 0, 150), 1.0f, 0);
    d3d9Device->BeginScene();

    d3d9Device->SetStreamSource(0, vertexBuffer, 0, sizeof(CUSTOMVERTEX));
    d3d9Device->SetIndices(indexBuffer);

    d3d9Device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, 8, 0, 12);

    d3d9Device->EndScene();
    d3d9Device->Present(nullptr, nullptr, nullptr, nullptr);
}

void DX9Cube::cleanup() {
    if (indexBuffer) {
        delete indexBuffer;
        indexBuffer = nullptr;
    }
    if (vertexBuffer) {
        delete vertexBuffer;
        vertexBuffer = nullptr;
    }
    if (d3d9Device) {
        delete d3d9Device;
        d3d9Device = nullptr;
    }
    if (d3d9) {
        delete d3d9;
        d3d9 = nullptr;
    }
}
