struct Obj141071CF0
{
    char pad0[0x60];
    float fX;
    float fY;
    float fZ;
};

// 0x0000000141071CF0
float sub_0000000141071CF0(const Obj141071CF0* pThis)
{
    return pThis->fY * pThis->fX * pThis->fZ;
}
