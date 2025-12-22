#pragma once

// Standard COM-like interface definition
#define PURE = 0
#define INTERFACE struct

// Forward declarations
struct IDirect3DDevice9;
struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;

// --- D3D Types ---

struct D3DMATRIX {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

enum D3DTRANSFORMSTATETYPE {
    D3DTS_WORLD = 256
};

struct D3DPRESENT_PARAMETERS {
    void* hDeviceWindow;
    unsigned int BackBufferWidth;
    unsigned int BackBufferHeight;
};

// --- Buffer Interfaces ---

INTERFACE IDirect3DVertexBuffer9 {
    virtual ~IDirect3DVertexBuffer9() {}
    virtual int Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) PURE;
    virtual int Unlock() PURE;
};

INTERFACE IDirect3DIndexBuffer9 {
    virtual ~IDirect3DIndexBuffer9() {}
    virtual int Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) PURE;
    virtual int Unlock() PURE;
};

// --- Main Interfaces ---

INTERFACE IDirect3D9 {
    virtual ~IDirect3D9() {}
    virtual int CreateDevice(unsigned int Adapter, unsigned int DeviceType, void* hFocusWindow, unsigned long BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface) PURE;
};

INTERFACE IDirect3DDevice9 {
    virtual ~IDirect3DDevice9() {}
    // Scene management
    virtual int Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned int Color, float Z, unsigned long Stencil) PURE;
    virtual int BeginScene() PURE;
    virtual int EndScene() PURE;
    virtual int Present(const void* pSourceRect, const void* pDestRect, void* hDestWindowOverride, const void* pDirtyRegion) PURE;

    // Transformations
    virtual int SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) PURE;

    // Buffer management
    virtual int CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned int Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void* pSharedHandle) PURE;
    virtual int CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned int Format, unsigned int Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void* pSharedHandle) PURE;
    virtual int SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) PURE;
    virtual int SetIndices(IDirect3DIndexBuffer9* pIndexData) PURE;

    // Drawing
    virtual int DrawIndexedPrimitive(unsigned int PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) PURE;
};

// Function to create the main D3D9 object
IDirect3D9* Direct3DCreate9(unsigned int SDKVersion);
