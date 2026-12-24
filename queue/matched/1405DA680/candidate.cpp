// iblis: std:c++17
// Hands the scene's main light to the renderer: its direction (normalised) with the side vector it makes with the
// x axis, then its colour, then two further light values.
#include <math.h>
#include <xmmintrin.h>

struct Renderer_1405DA680;
struct RendererVtbl_1405DA680
{
    void* apSlots0[45];
    void (*pfnSet168)(Renderer_1405DA680* pThis, float fValue);                                         // 0x168
    void (*pfnSet170)(Renderer_1405DA680* pThis, float fValue);                                         // 0x170
    void* apSlots1[58];
    void (*pfnSetLightColor)(Renderer_1405DA680* pThis, float fRed, float fGreen, float fBlue);          // 0x348
    void* apSlots2[7];
    void (*pfnSetLightDirection)(Renderer_1405DA680* pThis, float fX, float fY, float fZ, float fSideX, float fSideY, float fSideZ);   // 0x388
};

struct Renderer_1405DA680
{
    RendererVtbl_1405DA680* pVtbl;
};

struct Vector3_1405DA680
{
    float fX;
    float fY;
    float fZ;
};

inline Vector3_1405DA680 Cross_1405DA680(const Vector3_1405DA680& tA, const Vector3_1405DA680& tB)
{
    Vector3_1405DA680 tResult;
    tResult.fX = tA.fY * tB.fZ - tA.fZ * tB.fY;
    tResult.fY = tA.fZ * tB.fX - tA.fX * tB.fZ;
    tResult.fZ = tA.fX * tB.fY - tA.fY * tB.fX;
    return tResult;
}

struct Handle_1405DAED0
{
    Renderer_1405DA680* pRenderer;
};
extern Handle_1405DAED0 g_0000000141D39C80;   // 0x0000000141D39C80
extern char g_0000000141D39CA0[];   // 0x0000000141D39CA0
extern float g_0000000141D39CA4;   // 0x0000000141D39CA4
extern float g_0000000141D39CA8;   // 0x0000000141D39CA8
extern float g_0000000141D39CAC;   // 0x0000000141D39CAC
extern float g_0000000141D39CB0;   // 0x0000000141D39CB0
extern float g_0000000141D39CB4;   // 0x0000000141D39CB4
extern float g_0000000141D39CC0;   // 0x0000000141D39CC0
extern float g_0000000141D39CC4;   // 0x0000000141D39CC4

// 0x00000001405DA680
void sub_00000001405DA680()
{
    struct
    {
        float fX;
    } tLight;
    tLight.fX = g_0000000141D39CAC;
    const float fY = g_0000000141D39CB0;
    Vector3_1405DA680 tDirection;
    tDirection.fX = (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(tLight.fX * tLight.fX + fY * fY + g_0000000141D39CB4 * g_0000000141D39CB4)))) * tLight.fX;
    // non-original: an empty loop, only steers which registers the compiler hands out.
    for (int nNone = 0; nNone < 0; ++nNone) {}
    tDirection.fY = (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(tLight.fX * tLight.fX + fY * fY + g_0000000141D39CB4 * g_0000000141D39CB4)))) * fY;
    tDirection.fZ = (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(tLight.fX * tLight.fX + fY * fY + g_0000000141D39CB4 * g_0000000141D39CB4)))) * g_0000000141D39CB4;
    Vector3_1405DA680 tAxis = {1.0f, 0.0f, 0.0f};
    Vector3_1405DA680 tSide = Cross_1405DA680(tDirection, tAxis);
    Renderer_1405DA680* pRenderer = g_0000000141D39C80.pRenderer;
    pRenderer->pVtbl->pfnSetLightDirection(pRenderer, tDirection.fX, tDirection.fY, tDirection.fZ, tSide.fX, tSide.fY, tSide.fZ);
    pRenderer = g_0000000141D39C80.pRenderer;
    pRenderer->pVtbl->pfnSetLightColor(pRenderer, *reinterpret_cast<const float*>(g_0000000141D39CA0), g_0000000141D39CA4, g_0000000141D39CA8);
    pRenderer = g_0000000141D39C80.pRenderer;
    pRenderer->pVtbl->pfnSet168(pRenderer, g_0000000141D39CC0);
    pRenderer = g_0000000141D39C80.pRenderer;
    pRenderer->pVtbl->pfnSet170(pRenderer, g_0000000141D39CC4);
}
