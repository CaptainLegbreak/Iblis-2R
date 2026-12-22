// Writes the box that bounds a sphere.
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
// 0x00000001410557A0
void sub_00000001410557A0(const Sphere_1410557A0* pThis, Box_1410557A0* pBox)
{
    Vec3_1410557A0 vMax, vMin;
    for (int i = 0; i < 3; ++i)
    {
        vMax.v[i] = pThis->vCenter.v[i] + pThis->fRadius;
        vMin.v[i] = pThis->vCenter.v[i] - pThis->fRadius;
    }
    pBox->vMin = vMin;
    pBox->vMax = vMax;
}
