struct D2Vector3Strc
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08
};

// 0x0000000140F14320
float sub_0000000140F14320(D2Vector3Strc* pVector)
{
    float fX = pVector->fX;
    float fY = pVector->fY;
    return fY * fX * pVector->fZ;
}
