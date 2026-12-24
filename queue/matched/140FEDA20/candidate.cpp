struct Obj140FEDA20
{
    char pad0[0x60];
    float fX;
    float fY;
    float fZ;
};

// 0x0000000140FEDA20
float sub_0000000140FEDA20(const Obj140FEDA20* pThis)
{
    return pThis->fY * pThis->fX * pThis->fZ;
}
