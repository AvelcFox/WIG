#import "D3D9MetalTranslator.h"
#import <MetalKit/MetalKit.h>
#import <simd/simd.h>

// --- Metal Shaders ---
static const char* metalShaderSource = R"(
#include <metal_stdlib>
using namespace metal;

struct Uniforms {
    float4x4 worldMatrix;
};

struct VertexIn {
    float3 position [[attribute(0)]];
    uint color [[attribute(1)]];
};

struct VertexOut {
    float4 position [[position]];
    float4 color;
};

vertex VertexOut vertex_main(VertexIn input [[stage_in]],
                           constant Uniforms &uniforms [[buffer(1)]]) {
    VertexOut out;
    out.position = uniforms.worldMatrix * float4(input.position, 1.0);

    float r = float((input.color >> 16) & 0xFF) / 255.0;
    float g = float((input.color >> 8) & 0xFF) / 255.0;
    float b = float(input.color & 0xFF) / 255.0;
    float a = float((input.color >> 24) & 0xFF) / 255.0;
    out.color = float4(r, g, b, a);

    return out;
}

fragment float4 fragment_main(VertexOut input [[stage_in]]) {
    return input.color;
}
)";

// --- Global Entry Point ---
IDirect3D9* Direct3DCreate9(unsigned int SDKVersion) {
    return new D3D9Metal();
}

// --- D3D9Metal (IDirect3D9) Implementation ---
int D3D9Metal::CreateDevice(unsigned int Adapter, unsigned int DeviceType, void* hFocusWindow, unsigned long BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface) {
    MTKView* mtkView = (__bridge MTKView*)pPresentationParameters->hDeviceWindow;
    *ppReturnedDeviceInterface = new D3D9DeviceMetal(mtkView);
    return 0;
}
D3D9Metal::~D3D9Metal() {}

// --- Buffer Wrapper Implementations ---

D3D9VertexBufferMetal::D3D9VertexBufferMetal(id<MTLDevice> device, unsigned int length) {
    metalBuffer = [device newBufferWithLength:length options:MTLResourceStorageModeShared];
}
D3D9VertexBufferMetal::~D3D9VertexBufferMetal() {}
int D3D9VertexBufferMetal::Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) {
    *ppbData = [metalBuffer contents];
    return 0;
}
int D3D9VertexBufferMetal::Unlock() { return 0; }

D3D9IndexBufferMetal::D3D9IndexBufferMetal(id<MTLDevice> device, unsigned int length) {
    metalBuffer = [device newBufferWithLength:length options:MTLResourceStorageModeShared];
}
D3D9IndexBufferMetal::~D3D9IndexBufferMetal() {}
int D3D9IndexBufferMetal::Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) {
    *ppbData = [metalBuffer contents];
    return 0;
}
int D3D9IndexBufferMetal::Unlock() { return 0; }


// --- D3D9DeviceMetal (IDirect3DDevice9) Implementation ---

D3D9DeviceMetal::D3D9DeviceMetal(MTKView* mtkView) {
    view = mtkView;
    device = view.device;
    commandQueue = [device newCommandQueue];
    uniformBuffer = [device newBufferWithLength:sizeof(matrix_float4x4) options:MTLResourceStorageModeShared];
    currentCommandBuffer = nil;
    currentCommandEncoder = nil;
    activeVertexBuffer = nullptr;
    activeIndexBuffer = nullptr;
    streamStride = 0;
    createPipeline();
}

D3D9DeviceMetal::~D3D9DeviceMetal() {}

void D3D9DeviceMetal::createPipeline() {
    NSError* error = nil;
    NSString* shaderString = [NSString stringWithUTF8String:metalShaderSource];
    id<MTLLibrary> library = [device newLibraryWithSource:shaderString options:nil error:&error];

    id<MTLFunction> vertexFunction = [library newFunctionWithName:@"vertex_main"];
    id<MTLFunction> fragmentFunction = [library newFunctionWithName:@"fragment_main"];

    MTLRenderPipelineDescriptor* pipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    pipelineDescriptor.vertexFunction = vertexFunction;
    pipelineDescriptor.fragmentFunction = fragmentFunction;
    pipelineDescriptor.colorAttachments[0].pixelFormat = view.colorPixelFormat;

    pipelineState = [device newRenderPipelineStateWithDescriptor:pipelineDescriptor error:&error];
}

int D3D9DeviceMetal::Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned int Color, float Z, unsigned long Stencil) {
    float a = ((Color >> 24) & 0xff) / 255.0f;
    float r = ((Color >> 16) & 0xff) / 255.0f;
    float g = ((Color >> 8) & 0xff) / 255.0f;
    float b = (Color & 0xff) / 255.0f;
    view.clearColor = MTLClearColorMake(r, g, b, a);
    return 0;
}

int D3D9DeviceMetal::BeginScene() {
    currentCommandBuffer = [commandQueue commandBuffer];
    MTLRenderPassDescriptor* renderPassDescriptor = view.currentRenderPassDescriptor;
    if(renderPassDescriptor != nil) {
        currentCommandEncoder = [currentCommandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
    }
    return 0;
}

int D3D9DeviceMetal::EndScene() {
    if (currentCommandEncoder) {
        [currentCommandEncoder endEncoding];
        currentCommandEncoder = nil;
    }
    return 0;
}

int D3D9DeviceMetal::Present(const void* pSourceRect, const void* pDestRect, void* hDestWindowOverride, const void* pDirtyRegion) {
    id<CAMetalDrawable> drawable = view.currentDrawable;
    if (drawable && currentCommandBuffer) {
        [currentCommandBuffer presentDrawable:drawable];
        [currentCommandBuffer commit];
        currentCommandBuffer = nil;
    }
    return 0;
}

int D3D9DeviceMetal::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
    if (State == D3DTS_WORLD) {
        // D3DMATRIX is row-major, Metal's matrix_float4x4 is column-major.
        // We need to transpose the matrix.
        const float* m = &pMatrix->_11;
        matrix_float4x4 metalMatrix = {
            .columns[0] = { m[0], m[4], m[8], m[12] },
            .columns[1] = { m[1], m[5], m[9], m[13] },
            .columns[2] = { m[2], m[6], m[10], m[14] },
            .columns[3] = { m[3], m[7], m[11], m[15] }
        };
        memcpy([uniformBuffer contents], &metalMatrix, sizeof(metalMatrix));
    }
    return 0;
}

int D3D9DeviceMetal::CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned int Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void* pSharedHandle) {
    *ppVertexBuffer = new D3D9VertexBufferMetal(device, Length);
    return 0;
}

int D3D9DeviceMetal::CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned int Format, unsigned int Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void* pSharedHandle) {
    *ppIndexBuffer = new D3D9IndexBufferMetal(device, Length);
    return 0;
}

int D3D9DeviceMetal::SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) {
    activeVertexBuffer = static_cast<D3D9VertexBufferMetal*>(pStreamData);
    streamStride = Stride;
    return 0;
}

int D3D9DeviceMetal::SetIndices(IDirect3DIndexBuffer9* pIndexData) {
    activeIndexBuffer = static_cast<D3D9IndexBufferMetal*>(pIndexData);
    return 0;
}

int D3D9DeviceMetal::DrawIndexedPrimitive(unsigned int PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) {
    if (!currentCommandEncoder || !activeVertexBuffer || !activeIndexBuffer) {
        return -1;
    }

    [currentCommandEncoder setRenderPipelineState:pipelineState];
    [currentCommandEncoder setVertexBuffer:activeVertexBuffer->metalBuffer offset:0 atIndex:0];
    [currentCommandEncoder setVertexBuffer:uniformBuffer offset:0 atIndex:1];

    NSUInteger indexCount = primCount * 3;

    [currentCommandEncoder drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                               indexCount:indexCount
                                indexType:MTLIndexTypeUInt16
                              indexBuffer:activeIndexBuffer->metalBuffer
                        indexBufferOffset:startIndex * sizeof(short)];

    return 0;
}
