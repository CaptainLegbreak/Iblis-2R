// Fills a strided output of 12-byte values with the source's value when the source has the expected type.
struct Vec3_140F46530 { float x, y, z; };
struct Span_140F46530
{
    Vec3_140F46530* pData;
    unsigned nCount;
    unsigned nStride;
};
struct Source_140F46530
{
    char pad0[0x10];
    int nType;
    char pad14[0x4C];
    Vec3_140F46530 vValue;
};
struct Object_140F46530
{
    char pad0[0x18];
    Source_140F46530* pSource;
};

// 0x0000000140F46530
bool sub_0000000140F46530(Object_140F46530* pThis, Span_140F46530* pOut)
{
    Source_140F46530* pSource = pThis->pSource;
    if (!pSource || pSource->nType != 6)
        return false;
    if (!pOut->pData || !pOut->nCount || pOut->nStride != sizeof(Vec3_140F46530))
        return false;
    Vec3_140F46530* pEnd = (Vec3_140F46530*)((char*)pOut->pData + pOut->nCount * pOut->nStride);
    return [&]() -> bool
    {
        for (Vec3_140F46530* p = pOut->pData; p < pEnd; ++p)
            *p = pSource->vValue;
        return true;
    }();
}
