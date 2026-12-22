// Fills a strided output of 12-byte values with the source's value when the source has the expected type.
struct Vec3_140FCA800 { float x, y, z; };
struct Span_140FCA800
{
    Vec3_140FCA800* pData;
    unsigned nCount;
    unsigned nStride;
};
struct Source_140FCA800
{
    char pad0[0x10];
    int nType;
    char pad14[0x4C];
    Vec3_140FCA800 vValue;
};
struct Object_140FCA800
{
    char pad0[0x18];
    Source_140FCA800* pSource;
};

// 0x0000000140FCA800
bool sub_0000000140FCA800(Object_140FCA800* pThis, Span_140FCA800* pOut)
{
    Source_140FCA800* pSource = pThis->pSource;
    if (!pSource || pSource->nType != 6)
        return false;
    if (!pOut->pData || !pOut->nCount || pOut->nStride != sizeof(Vec3_140FCA800))
        return false;
    Vec3_140FCA800* pEnd = (Vec3_140FCA800*)((char*)pOut->pData + pOut->nCount * pOut->nStride);
    return [&]() -> bool
    {
        for (Vec3_140FCA800* p = pOut->pData; p < pEnd; ++p)
            *p = pSource->vValue;
        return true;
    }();
}
