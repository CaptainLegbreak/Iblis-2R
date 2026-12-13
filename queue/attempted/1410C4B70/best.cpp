struct sub_00000001410C4B70_Dims
{
    int nX;
    int nY;
    int nZ;
};

struct sub_00000001410C4B70_Buffer
{
    char pad0[0x10];
    void* pData;
};

struct sub_00000001410C4B70_Obj
{
    sub_00000001410C4B70_Buffer* pBuffer;
};

void sub_00000001410C4A80(sub_00000001410C4B70_Obj* pThis, void* pA, const sub_00000001410C4B70_Dims* pDims, void* pB, int nBytes, void* pC);   // 0x00000001410C4A80
void sub_00000001410DB7C0(void* pDest, void* pSrc, int nSize);   // 0x00000001410DB7C0

// Builds the 4-byte-per-element buffer for the dimensions, then clears it.
// 0x00000001410C4B70
sub_00000001410C4B70_Obj* sub_00000001410C4B70(sub_00000001410C4B70_Obj* pThis, void* pA, const sub_00000001410C4B70_Dims* pDims, void* pB, int nUnused, void* pC)
{
    sub_00000001410C4A80(pThis, pA, pDims, pB, 4, pC);
    if (pThis->pBuffer)
        sub_00000001410DB7C0(pThis->pBuffer->pData, pThis->pBuffer->pData, pDims->nX * (pDims->nZ * pDims->nY) * 4);
    return pThis;
}
