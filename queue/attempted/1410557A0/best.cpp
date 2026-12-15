struct Vec3_1410557A0
{
    float v[3];
};

struct Box_1410557A0
{
    Vec3_1410557A0 vMin;            // 0x00
    Vec3_1410557A0 vMax;            // 0x0C
};

struct Sphere_1410557A0
{
    char pad00[0x4C];
    Vec3_1410557A0 vCenter;         // 0x4C
    char pad58[0x60 - 0x58];
    float fRadius;                  // 0x60
};

inline Vec3_1410557A0 Offset_1410557A0(const Vec3_1410557A0& vBase, float fDelta)
{
    Vec3_1410557A0 vResult;
    vResult.v[0] = vBase.v[0] + fDelta;
    vResult.v[1] = vBase.v[1] + fDelta;
    vResult.v[2] = vBase.v[2] + fDelta;
    return vResult;
}

// Writes the box that bounds the sphere.
// 0x00000001410557A0
void sub_00000001410557A0(const Sphere_1410557A0* pThis, Box_1410557A0* pBox)
{
    Box_1410557A0 tBox;
    tBox.vMin = Offset_1410557A0(pThis->vCenter, -pThis->fRadius);
    tBox.vMax = Offset_1410557A0(pThis->vCenter, pThis->fRadius);
    *pBox = tBox;
}
