#pragma strict_gs_check(on)

struct Vec3_140FAE530
{
    float x, y, z;
    Vec3_140FAE530() {}
    Vec3_140FAE530(float fX, float fY, float fZ) { const float aIn[3] = { fX, fY, fZ }; for (int i = 0; i < 3; ++i) (&x)[i] = aIn[i]; }
    Vec3_140FAE530 operator*(float f) const { return Vec3_140FAE530(x * f, y * f, z * f); }
};

extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Point_140FAE530
{
    int n00;
    Vec3_140FAE530 tPosition;               // 0x04
    Vec3_140FAE530 tProjected;              // 0x10
    float fW;                               // 0x1C

    void Normalize();
};

// Divides the homogeneous position by w into the projected point; with w zero, both are set to the fallback value.
// 0x0000000140FAE530
void Point_140FAE530::Normalize()
{
    if (fW == 0.0f)
    {
        tProjected = Vec3_140FAE530(g_0000000141F78F58, g_0000000141F78F58, g_0000000141F78F58);
        tPosition = Vec3_140FAE530(g_0000000141F78F58, g_0000000141F78F58, g_0000000141F78F58);
    }
    else
        tProjected = tPosition * (1.0f / fW);
}
