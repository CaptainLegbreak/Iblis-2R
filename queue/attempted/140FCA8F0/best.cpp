// Fills a strided output of 12-byte values with the source's value when the source has the expected type.
struct Vec3_140FCA8F0 { float x, y, z; };
struct Span_140FCA8F0
{
    Vec3_140FCA8F0* pData;
    unsigned nCount;
    unsigned nStride;
};
struct Source_140FCA8F0
{
    char pad0[0x10];
    int nType;
    char pad14[0x4C];
    Vec3_140FCA8F0 vValue;
};
struct Object_140FCA8F0
{
    char pad0[0x18];
    Source_140FCA8F0* pSource;
};

// 0x0000000140FCA8F0
bool sub_0000000140FCA8F0(Object_140FCA8F0* pThis, Span_140FCA8F0* pOut)
{
    Source_140FCA8F0* pSource = pThis->pSource;
    if (!pSource || pSource->nType != 0)
        return false;
    if (!pOut->pData || !pOut->nCount || pOut->nStride != sizeof(Vec3_140FCA8F0))
        return false;
    Vec3_140FCA8F0* pEnd = (Vec3_140FCA8F0*)((char*)pOut->pData + pOut->nCount * pOut->nStride);
    for (Vec3_140FCA8F0* p = pOut->pData; p < pEnd; ++p)
        *p = pSource->vValue;
    return true;
}
