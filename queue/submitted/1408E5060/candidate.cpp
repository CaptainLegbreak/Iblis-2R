#include <cstring>
struct D2Object1408E3FB0Strc
{
    float f0;                               // 0x00
    float f4;                               // 0x04
    float f8;                               // 0x08
    float fC;                               // 0x0C
    int n10;                                // 0x10
};
D2Object1408E3FB0Strc* sub_00000001408E3FB0(D2Object1408E3FB0Strc* pObject);   // 0x00000001408E3FB0

struct Vector3
{
    float x, y, z;
    Vector3() {}
    Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    Vector3& operator=(const Vector3& t) { x = t.x; y = t.y; z = t.z; return *this; }
};
struct Vector2
{
    float x, y;
    Vector2() {}
    Vector2(float fX, float fY) : x(fX), y(fY) {}
    Vector2& operator=(const Vector2& t) { x = t.x; y = t.y; return *this; }
};
struct Vertex
{
    Vector3 tPosition;                      // 0x00
    Vector2 tTexture;                       // 0x0C
    __forceinline Vertex() { sub_00000001408E3FB0((D2Object1408E3FB0Strc*)this); }
};

struct Slice_1409A2380{unsigned long long handle;char* data;unsigned offset,size;};
struct Context_1409A2380;struct Node_1409A2380;
struct Owner_1409A2380{Context_1409A2380* context;Node_1409A2380* current;Slice_1409A2380 Allocate(unsigned,unsigned); // 0x00000001409A2380
};

struct Device;
struct DeviceVtbl
{
    void* apSlots[0x298 / 8];
    void (*SetVertexBuffer)(Device* pDevice, unsigned int nSlot, void* pLayout, unsigned long long nHandle, unsigned int nOffset, unsigned int nSize);   // 0x298
};
struct Device
{
    DeviceVtbl* pVtbl;
};
struct DeviceHolder
{
    char pad00[0x20];
    Device tDevice;                         // 0x20
};
struct Frame
{
    void* p00;                              // 0x00
    DeviceHolder* pHolder;                  // 0x08
};
struct FrameRef
{
    Frame* pFrame;                          // 0x00
};

// Part of a vertex buffer.
struct Range { unsigned long long nHandle; unsigned int nOffset, nSize; };
// Takes room from the frame's buffer and copies the data there.
static inline Range Upload(Owner_1409A2380& tOwner, const void* pData, unsigned int nSize, unsigned int nAlignment)
{
    Slice_1409A2380 tSlice = tOwner.Allocate(nSize, nAlignment);
    Range tRange;
    void* pTo = tSlice.data;
    tRange.nHandle = tSlice.handle;
    memcpy(pTo, pData, nSize);
    tRange.nOffset = tSlice.offset;
    tRange.nSize = tSlice.size;
    return tRange;
}
// The edges of a quad on the screen and in its texture.
struct Quad
{
    int n00;                                // 0x00
    float fRight;                           // 0x04
    float fTop;                             // 0x08
    float fLeft;                            // 0x0C
    float fBottom;                          // 0x10
    Vector2 tA;                             // 0x14
    Vector2 tB;                             // 0x1C
};
struct QuadDrawer
{
    char pad00[0x70];
    Owner_1409A2380 tVertices;              // 0x70
    char pad80[0x40];
    void* pLayout;                          // 0xC0
};

// Writes the four corners of a quad into the vertex buffer and binds it.
// 0x00000001408E5060
void sub_00000001408E5060(QuadDrawer* pThis, const Quad* pQuad, FrameRef* pFrame, unsigned int nWidth, unsigned int nHeight)
{
    const float fLeft = (float)nWidth / 2.0f - pQuad->fLeft;
    const float fRight = (float)nWidth / 2.0f - pQuad->fRight;
    const float fTop = (float)nHeight / 2.0f + pQuad->fTop;
    const float fBottom = (float)nHeight / 2.0f + pQuad->fBottom;

    Vertex aVertices[4];
    aVertices[0].tPosition = Vector3(fLeft, fTop, 1.0f);
    aVertices[1].tPosition = Vector3(fRight, fTop, 1.0f);
    aVertices[2].tPosition = Vector3(fLeft, fBottom, 1.0f);
    aVertices[3].tPosition = Vector3(fRight, fBottom, 1.0f);
    aVertices[0].tTexture = Vector2(pQuad->tB.x, pQuad->tA.y);
    aVertices[1].tTexture = pQuad->tA;
    aVertices[2].tTexture = pQuad->tB;
    aVertices[3].tTexture = Vector2(pQuad->tA.x, pQuad->tB.y);

    Range tSlice = Upload(pThis->tVertices, aVertices, sizeof(aVertices), 256);
    Device* pDevice = &pFrame->pFrame->pHolder->tDevice;
    pDevice->pVtbl->SetVertexBuffer(pDevice, 0, pThis->pLayout, tSlice.nHandle, tSlice.nOffset, tSlice.nSize);
}
