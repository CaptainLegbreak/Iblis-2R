// Hands the scene's main light to the renderer: its direction (normalised) with the side vector it makes with the
// x axis, then its colour, then two further light values.
#include <math.h>

struct Renderer_14064A030;
struct RendererVtbl_14064A030
{
    void* apSlots0[45];
    void (*pfnSet168)(Renderer_14064A030* pThis, float fValue);                                         // 0x168
    void (*pfnSet170)(Renderer_14064A030* pThis, float fValue);                                         // 0x170
    void* apSlots1[58];
    void (*pfnSetLightColor)(Renderer_14064A030* pThis, float fRed, float fGreen, float fBlue);          // 0x348
    void* apSlots2[7];
    void (*pfnSetLightDirection)(Renderer_14064A030* pThis, float fX, float fY, float fZ, float fSideX, float fSideY, float fSideZ);   // 0x388
};

struct Renderer_14064A030
{
    RendererVtbl_14064A030* pVtbl;
};

struct Vector3_14064A030
{
    float fX;
    float fY;
    float fZ;
};

inline Vector3_14064A030 Cross_14064A030(const Vector3_14064A030& tA, const Vector3_14064A030& tB)
{
    Vector3_14064A030 tResult;
    tResult.fX = tA.fY * tB.fZ - tA.fZ * tB.fY;
    tResult.fY = tA.fZ * tB.fX - tA.fX * tB.fZ;
    tResult.fZ = tA.fX * tB.fY - tA.fY * tB.fX;
    return tResult;
}

extern Renderer_14064A030* g_0000000141E28F00;   // 0x0000000141E28F00
extern float g_0000000141E28F20;   // 0x0000000141E28F20
extern float g_0000000141E28F24;   // 0x0000000141E28F24
extern float g_0000000141E28F28;   // 0x0000000141E28F28
extern float g_0000000141E28F2C;   // 0x0000000141E28F2C
extern float g_0000000141E28F30;   // 0x0000000141E28F30
extern float g_0000000141E28F34;   // 0x0000000141E28F34
extern float g_0000000141E28F40;   // 0x0000000141E28F40
extern float g_0000000141E28F44;   // 0x0000000141E28F44

// 0x000000014064A030
void sub_000000014064A030()
{
    float fX = g_0000000141E28F2C;
    float fY = g_0000000141E28F30;
    float fZ = g_0000000141E28F34;
    float fInverse = 1.0f / sqrtf(fX * fX + fY * fY + fZ * fZ);
    Vector3_14064A030 tDirection;
    tDirection.fX = fInverse * fX;
    tDirection.fY = fInverse * fY;
    tDirection.fZ = fInverse * fZ;
    Vector3_14064A030 tAxis = {1.0f, 0.0f, 0.0f};
    Vector3_14064A030 tSide = Cross_14064A030(tDirection, tAxis);
    Renderer_14064A030* pRenderer = g_0000000141E28F00;
    pRenderer->pVtbl->pfnSetLightDirection(pRenderer, tDirection.fX, tDirection.fY, tDirection.fZ, tSide.fX, tSide.fY, tSide.fZ);
    pRenderer = g_0000000141E28F00;
    pRenderer->pVtbl->pfnSetLightColor(pRenderer, g_0000000141E28F20, g_0000000141E28F24, g_0000000141E28F28);
    pRenderer = g_0000000141E28F00;
    pRenderer->pVtbl->pfnSet168(pRenderer, g_0000000141E28F40);
    pRenderer = g_0000000141E28F00;
    pRenderer->pVtbl->pfnSet170(pRenderer, g_0000000141E28F44);
}
