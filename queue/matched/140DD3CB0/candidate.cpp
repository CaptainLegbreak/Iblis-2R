struct Store_140DD3CB0
{
    char unk0x00[0x2C];
    unsigned int nFlags;                        // 0x2C, 0x400 and 0x40 tested here
    char unk0x30[0x0C];
    unsigned int nSize;                         // 0x3C
    char unk0x40[0x10];
    unsigned int nState;                        // 0x50, bit 0x10 cleared here
    char unk0x54[0x7C];
    void* pPending;                             // 0xD0
    char unk0xD8[0x160];
    Store_140DD3CB0* pBacking;                  // 0x238
};

int sub_0000000140DD3580(Store_140DD3CB0* pStore, int nUnknown, unsigned int nSize, void* pUnknown, bool bUnknown);   // 0x0000000140DD3580
void sub_0000000140D91040(Store_140DD3CB0* pStore, unsigned int nStart, unsigned int nCount);   // 0x0000000140D91040

// Brings the store in line with its backing store: syncs up to the smaller size (or the backing size), then clears
// the tail of the backing store past that size. Returns the sync's error, except 0x16 which is ignored.
// 0x0000000140DD3CB0
int sub_0000000140DD3CB0(Store_140DD3CB0* pStore)
{
    Store_140DD3CB0* pBacking = pStore->pBacking;
    if (pBacking)
    {
        unsigned int nSize;
        if ((pStore->nFlags & 0x400) || (nSize = pStore->nSize) > pBacking->nSize || pStore->pPending
            || !(pBacking->nFlags & 0x40))
            nSize = pBacking->nSize;
        int nResult = sub_0000000140DD3580(pStore, 0, nSize, 0, false);
        if (nResult && nResult != 0x16)
            return nResult;
        Store_140DD3CB0* pCurrent = pStore->pBacking;
        unsigned int nBackingSize = pCurrent->nSize;
        if (nSize < nBackingSize)
            sub_0000000140D91040(pCurrent, nSize, nBackingSize - nSize);
    }
    pStore->nState &= ~0x10u;
    return 0;
}
