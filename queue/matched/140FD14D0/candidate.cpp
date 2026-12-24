// Writes the box that bounds a sphere.
struct Vec3_140FD14D0
{
    float v[3];
};
struct Box_140FD14D0
{
    Vec3_140FD14D0 vMin;            // 0x00
    Vec3_140FD14D0 vMax;            // 0x0C
};
struct Sphere_140FD14D0
{
    char pad00[0x4C];
    Vec3_140FD14D0 vCenter;         // 0x4C
    char pad58[0x60 - 0x58];
    float fRadius;                  // 0x60
};
// 0x0000000140FD14D0
void sub_0000000140FD14D0(const Sphere_140FD14D0* pThis, Box_140FD14D0* pBox)
{
    Vec3_140FD14D0 vMax, vMin;
    for (int i = 0; i < 3; ++i)
    {
        vMax.v[i] = pThis->vCenter.v[i] + pThis->fRadius;
        vMin.v[i] = pThis->vCenter.v[i] - pThis->fRadius;
    }
    pBox->vMin = vMin;
    pBox->vMax = vMax;
}
