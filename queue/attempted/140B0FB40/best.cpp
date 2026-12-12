// Reads a 16-bit code by slot: from the inline buffer when bit 1 is set, else from the heap buffer; 0xFFFF past the end.
struct sub_0000000140B0FB40_Codes
{
    char unk0x00[0x18];
    short nInfo;                 // +0x18
    unsigned short aInline[1];   // +0x1A
    unsigned int nHeapCount;     // +0x1C
    char unk0x20[0x08];
    unsigned short* pHeap;       // +0x28
    char unk0x30[0x20];
    struct { int nIndex; int nExtra; }* pSlots;   // +0x50
};

// 0x0000000140B0FB40
unsigned short sub_0000000140B0FB40(sub_0000000140B0FB40_Codes* pThis, int nSlot)
{
    int nIndex = pThis->pSlots[nSlot].nIndex;
    int nInfo = pThis->nInfo;
    unsigned int nCount = pThis->nInfo >= 0 ? nInfo >> 5 : pThis->nHeapCount;
    if ((unsigned int)nIndex >= nCount)
        return 0xFFFF;
    const unsigned short* pData = (nInfo & 2) ? pThis->aInline : pThis->pHeap;
    return pData[nIndex];
}
