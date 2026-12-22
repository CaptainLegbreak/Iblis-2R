#pragma strict_gs_check(on)

struct Vec3_141032800
{
    float x, y, z;
    Vec3_141032800() {}
    Vec3_141032800(float fX, float fY, float fZ) { const float aIn[3] = { fX, fY, fZ }; for (int i = 0; i < 3; ++i) (&x)[i] = aIn[i]; }
    Vec3_141032800 operator*(float f) const { return Vec3_141032800(x * f, y * f, z * f); }
};

extern float g_0000000142068548;   // 0x0000000142068548

struct Point_141032800
{
    int n00;
    Vec3_141032800 tPosition;               // 0x04
    Vec3_141032800 tProjected;              // 0x10
    float fW;                               // 0x1C

    void Normalize();
};

// Divides the homogeneous position by w into the projected point; with w zero, both are set to the fallback value.
// 0x0000000141032800
void Point_141032800::Normalize()
{
    if (fW == 0.0f)
    {
        tProjected = Vec3_141032800(g_0000000142068548, g_0000000142068548, g_0000000142068548);
        tPosition = Vec3_141032800(g_0000000142068548, g_0000000142068548, g_0000000142068548);
    }
    else
        tProjected = tPosition * (1.0f / fW);
}
