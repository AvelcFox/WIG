#pragma once
#include "../DX9Cube/d3d9_mock.h"

// Forward-declare Objective-C types
#import <objc/objc.h>
@protocol MTLDevice;
@protocol MTLCommandQueue;
@protocol MTLBuffer;
@protocol MTLRenderPipelineState;
@protocol MTLCommandBuffer;
@protocol MTLRenderCommandEncoder;
@class MTKView;

// --- Buffer Wrapper Classes ---

class D3D9VertexBufferMetal : public IDirect3DVertexBuffer9 {
public:
    D3D9VertexBufferMetal(id<MTLDevice> device, unsigned int length);
    virtual ~D3D9VertexBufferMetal();
    int Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) override;
    int Unlock() override;

    id<MTLBuffer> metalBuffer;
};

class D3D9IndexBufferMetal : public IDirect3DIndexBuffer9 {
public:
    D3D9IndexBufferMetal(id<MTLDevice> device, unsigned int length);
    virtual ~D3D9IndexBufferMetal();
    int Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) override;
    int Unlock() override;

    id<MTLBuffer> metalBuffer;
};

// --- Main Device Class ---

class D3D9DeviceMetal : public IDirect3DDevice9 {
public:
    D3D9DeviceMetal(MTKView* mtkView);
    virtual ~D3D9DeviceMetal();

    // Scene management
    int Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned int Color, float Z, unsigned long Stencil) override;
    int BeginScene() override;
    int EndScene() override;
    int Present(const void* pSourceRect, const void* pDestRect, void* hDestWindowOverride, const void* pDirtyRegion) override;

    // Transformations
    int SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) override;

    // Buffer management
    int CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned int Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void* pSharedHandle) override;
    int CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned int Format, unsigned int Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void* pSharedHandle) override;
    int SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) override;
    int SetIndices(IDirect3DIndexBuffer9* pIndexData) override;

    // Drawing
    int DrawIndexedPrimitive(unsigned int PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) override;

private:
    void createPipeline();

    MTKView* view;
    id<MTLDevice> device;
    id<MTLCommandQueue> commandQueue;
    id<MTLRenderPipelineState> pipelineState;
    id<MTLBuffer> uniformBuffer;

    // Active rendering state
    id<MTLCommandBuffer> currentCommandBuffer;
    id<MTLRenderCommandEncoder> currentCommandEncoder;

    // Active buffer state
    D3D9VertexBufferMetal* activeVertexBuffer;
    D3D9IndexBufferMetal* activeIndexBuffer;
    unsigned int streamStride;
};

// --- Main D3D9 Object ---

class D3D9Metal : public IDirect3D9 {
public:
    virtual ~D3D9Metal();
    int CreateDevice(unsigned int Adapter, unsigned int DeviceType, void* hFocusWindow, unsigned long BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface) override;
};
