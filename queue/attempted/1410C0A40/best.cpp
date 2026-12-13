struct Dims_1410C0A40
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

struct Storage_1410C0A40
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_1410C0A40
{
    Storage_1410C0A40* pStorage;                  // 0x00
};

void sub_00000001410C06A0(Object_1410C0A40* pThis, void* pSource, Dims_1410C0A40* pDims, void* pFormat, int nElementSize, void* pContext); // 0x00000001410C06A0
void sub_00000001410DB7C0(void* pDest, void* pSource, int nSize); // 0x00000001410DB7C0

// 0x00000001410C0A40
Object_1410C0A40* sub_00000001410C0A40(Object_1410C0A40* pThis, void* pSource, Dims_1410C0A40* pDims, void* pFormat, void* pContext)
{
    sub_00000001410C06A0(pThis, pSource, pDims, pFormat, 4, pContext);
    if (pThis->pStorage)
        sub_00000001410DB7C0(pThis->pStorage->pData, pThis->pStorage->pData, pDims->nWidth * (pDims->nDepth * pDims->nHeight) * 4);
    return pThis;
}
