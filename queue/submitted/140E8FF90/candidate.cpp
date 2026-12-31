struct Vector3_140E57180
{
    float fX;                           // 0x00
    float fY;                           // 0x04
    float fZ;                           // 0x08
};
struct Box_140E57180
{
    float aMin[3];                      // 0x00
    float aMax[3];                      // 0x0C
};
// The size of a box. Its body is written here because the caller goes by the registers it leaves alone.
// 0x0000000140E57180
static __declspec(noinline) Vector3_140E57180* sub_0000000140E57180(const Box_140E57180* pBox, Vector3_140E57180* pSize)
{
    pSize->fX = pBox->aMax[0] - pBox->aMin[0];
    pSize->fY = pBox->aMax[1] - pBox->aMin[1];
    pSize->fZ = pBox->aMax[2] - pBox->aMin[2];
    return pSize;
}
#pragma float_control(precise, off)
// Whether a box has no room inside.
// 0x0000000140E8FF90
bool sub_0000000140E8FF90(const Box_140E57180* pBox)
{
    Vector3_140E57180 tSize;
    const Vector3_140E57180* p = sub_0000000140E57180(pBox, &tSize);
    const float* pSide = &p->fX;
    float fRoom = pSide[0];
    for (int i = 1; i < 3; ++i)
        fRoom *= pSide[i];
    return fRoom == 0.0f;
}
