struct Entry_14056BFB0 { char aData[0xD8]; };
struct Pool_14056BFB0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
    char unk0x18[0x38 - 0x18];
    Entry_14056BFB0* pEntries;              // 0x38
};
Pool_14056BFB0* sub_0000000140595610(void* pOwner);   // 0x0000000140595610
// Looks up a handle (slot in the low byte, page in the next 12 bits) and returns its entry, or null for a free slot.
// 0x000000014056BFB0
Entry_14056BFB0* sub_000000014056BFB0(void* pOwner, unsigned int nHandle)
{
    Pool_14056BFB0* pPool = sub_0000000140595610(pOwner);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage >= (unsigned long long)(pPool->pPagesEnd - pPool->pPagesBegin))
        return nullptr;
    unsigned int* pPage = pPool->pPagesBegin[nPage];
    if (!pPage)
        return nullptr;
    const unsigned char nSlot = (unsigned char)nHandle;
    if ((pPage[nSlot] & 0xFFFFF) == 0xFFFFF)
        return nullptr;
    return &pPool->pEntries[pPage[nSlot]];
}
