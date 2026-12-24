struct Object_140EA6B30
{
    char _unk0x00[0x0C];
    int nCount;                     // 0x0C
};

void* sub_0000000140EA6BA0(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140EA6BA0
void* sub_0000000140EA6F70(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140EA6F70
void* sub_0000000140EA7290(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140EA7290
void* sub_0000000140EA7670(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140EA7670

// Picks the routine for 4, 8, 12 or 16-byte elements; any other size does nothing and returns the destination.
// 0x0000000140EA6B30
void* sub_0000000140EA6B30(Object_140EA6B30* pThis, void* pSource, void* pDest, int nElementSize, void* pArg)
{
    int nCount = pThis->nCount;
    switch (nElementSize)
    {
    case 4:
        return sub_0000000140EA6BA0(pSource, pDest, pArg, nCount);
    case 8:
        return sub_0000000140EA6F70(pSource, pDest, pArg, nCount);
    case 12:
        return sub_0000000140EA7290(pSource, pDest, pArg, nCount);
    case 16:
        return sub_0000000140EA7670(pSource, pDest, pArg, nCount);
    }
    return pDest;
}
