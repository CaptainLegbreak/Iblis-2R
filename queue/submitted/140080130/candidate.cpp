extern "C" float atanf(float);
extern int g_0000000141999C2C;   // 0x0000000141999C2C
extern int g_0000000141999C28;   // 0x0000000141999C28
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141DD23BC;   // 0x0000000141DD23BC
extern int g_0000000141DD23C0;   // 0x0000000141DD23C0
struct Camera_14058B180
{
    char aPad000[0x12C];
    float fValue;                           // 0x12C
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

inline void ToFlat_140080130(int* pX, int* pY)
{
    if (g_0000000141999C2C && g_0000000141999C28)
    {
        *pY -= *pY / 40;
        const int nHalf = g_000000014189D3E0 / 2;
        *pX += (*pX - nHalf) * (40 - *pY / 4) / nHalf;
    }
}
inline int GetShift_140080130()
{
    switch (g_0000000141DD23B8)
    {
    case 1:
        return -(g_000000014189D3E0 / 4);
    case 2:
        return g_000000014189D3E0 / 4;
    default:
        return 0;
    }
}
inline float GetZoom_140080130()
{
    sub_00000001407EA880();
    const float fAngle = atanf(0.03f);
    Camera_14058B180* pCamera = sub_0000000140801D40();
    return pCamera->fValue / ((fAngle + fAngle) * 180.0f / 3.1415927f);
}

inline void Set_140080130(int* pX, int* pY, int x, int y) { y *= 2; *pX = (y + x) >> 5; *pY = (y - x) >> 5; }

// Turns a point on the screen into the tile under it.
// 0x0000000140080130
void sub_0000000140080130(int* pX, int* pY)
{
    int nX = *pX;
    int nY = *pY;
    if (g_0000000141999C2C && g_0000000141999C28)
    {
        nY -= nY / 40;
        const int nHalf = g_000000014189D3E0 / 2;
        nX += (nX - nHalf) * (40 - nY / 4) / nHalf;
    }
    const int nShift = GetShift_140080130();
    const int nLeft = g_0000000141DD23C0 - static_cast<int>(GetZoom_140080130() * static_cast<float>(nShift)) + nX;
    const int nTop = (g_0000000141DD23BC + nY) * 2;
    *pX = (nTop + nLeft) >> 5;
    *pY = (nTop - nLeft) >> 5;
}
