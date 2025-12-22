//
//  Use this file to import your target's public headers that you would like to expose to Swift.
//

#ifdef __cplusplus
extern "C" {
#endif

struct DX9Cube; // Forward declaration

DX9Cube* createCube();
void destroyCube(DX9Cube* cube);
bool initializeCube(DX9Cube* cube, void* windowHandle);
void renderCube(DX9Cube* cube);

#ifdef __cplusplus
}
#endif
