struct Object_140F2AE60
{
    char _unk0x00[0x0C];
    int nCount;                     // 0x0C
};

void* sub_0000000140F2AED0(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140F2AED0
void* sub_0000000140F2B2A0(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140F2B2A0
void* sub_0000000140F2B5C0(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140F2B5C0
void* sub_0000000140F2B9A0(void* pSource, void* pDest, void* pArg, int nCount);   // 0x0000000140F2B9A0

// Picks the routine for 4, 8, 12 or 16-byte elements; any other size does nothing and returns the destination.
// 0x0000000140F2AE60
void* sub_0000000140F2AE60(Object_140F2AE60* pThis, void* pSource, void* pDest, int nElementSize, void* pArg)
{
    int nCount = pThis->nCount;
    switch (nElementSize)
    {
    case 4:
        return sub_0000000140F2AED0(pSource, pDest, pArg, nCount);
    case 8:
        return sub_0000000140F2B2A0(pSource, pDest, pArg, nCount);
    case 12:
        return sub_0000000140F2B5C0(pSource, pDest, pArg, nCount);
    case 16:
        return sub_0000000140F2B9A0(pSource, pDest, pArg, nCount);
    }
    return pDest;
}
