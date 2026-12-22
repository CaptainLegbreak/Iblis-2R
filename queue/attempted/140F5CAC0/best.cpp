struct Color_140F5CAC0
{
    float r, g, b, a;
};

struct Vector3_1410171C0
{
    float x, y, z;
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

Vector3_1410171C0 sub_0000000140F08AE0(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08AE0

inline Color_140F5CAC0 WithRgb_140F5CAC0(const Vector3_1410171C0& tRgb, float fAlpha)
{
    Color_140F5CAC0 tColor;
    tColor.r = tRgb.x;
    tColor.g = tRgb.y;
    tColor.b = tRgb.z;
    tColor.a = fAlpha;
    return tColor;
}

// Converts the colour's RGB one way (mode 1) or back (mode 2) in the current space, keeping alpha; any other mode copies.
// 0x0000000140F5CAC0
Color_140F5CAC0 sub_0000000140F5CAC0(const Color_140F5CAC0& tColor, int nMode)
{
    if (nMode == 1)
        return WithRgb_140F5CAC0(sub_0000000140F08AE0(0, g_0000000141F64F2C, &tColor, false), tColor.a);
    if (nMode == 2)
        return WithRgb_140F5CAC0(sub_0000000140F08AE0(0, g_0000000141F64F2C, &tColor, true), tColor.a);
    return tColor;
}
