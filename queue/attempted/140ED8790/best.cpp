struct Color_140ED8790
{
    float r, g, b, a;
};

struct Vector3_140F92EF0
{
    float x, y, z;
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

Vector3_140F92EF0 sub_0000000140E847B0(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E847B0

inline Color_140ED8790 WithRgb_140ED8790(const Vector3_140F92EF0& tRgb, float fAlpha)
{
    Color_140ED8790 tColor;
    tColor.r = tRgb.x;
    tColor.g = tRgb.y;
    tColor.b = tRgb.z;
    tColor.a = fAlpha;
    return tColor;
}

// Converts the colour's RGB one way (mode 1) or back (mode 2) in the current space, keeping alpha; any other mode copies.
// 0x0000000140ED8790
Color_140ED8790 sub_0000000140ED8790(const Color_140ED8790& tColor, int nMode)
{
    if (nMode == 1)
        return WithRgb_140ED8790(sub_0000000140E847B0(0, g_0000000141E75CBC, &tColor, false), tColor.a);
    if (nMode == 2)
        return WithRgb_140ED8790(sub_0000000140E847B0(0, g_0000000141E75CBC, &tColor, true), tColor.a);
    return tColor;
}
