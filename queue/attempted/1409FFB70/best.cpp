// Selects the items whose bit is set in a byte mask (most significant bit first), marking each once and collecting
// the marked ones, then sorts the collection by key (insertion sort, ascending).
struct Item_1409FFB70
{
    int nKey;                           // 0x00
    char pad04[0x0C];
    unsigned int nFlags;                // 0x10
    char pad14[0x0C];
    int nSlot;                          // 0x20
    char pad24[4];
};

struct Selection_1409FFB70
{
    unsigned int nCount;                // 0x00
    unsigned int nSelected;             // 0x04
    Item_1409FFB70* pItems;             // 0x08
    Item_1409FFB70** ppSelected;        // 0x10
};

struct Mask_1409FFB70
{
    unsigned int nBits;                 // 0x00
    const unsigned char* pBytes;        // 0x08
};

// 0x00000001409FFB70
void sub_00000001409FFB70(Selection_1409FFB70* pThis, const Mask_1409FFB70* pMask)
{
    const unsigned char* pBytes = pMask->pBytes;
    unsigned int nBits = pMask->nBits;
    int nBit = 0;
    int nByte = 0;
    unsigned int nSelected = 0;
    Item_1409FFB70* pItem = pThis->pItems;
    for (unsigned int n = pThis->nCount; n; --n, ++pItem)
    {
        pItem->nFlags &= ~4u;
        pItem->nSlot = -1;
    }
    for (unsigned long long i = 0; i < nBits; ++i)
    {
        if (!nBit)
        {
            nByte = *pBytes++;
            nBit = 0x80;
        }
        if (nBit & nByte)
        {
            Item_1409FFB70* pMarked = &pThis->pItems[i];
            if (!(pMarked->nFlags & 4))
            {
                pMarked->nFlags |= 4;
                if (nSelected < pThis->nCount)
                    pThis->ppSelected[nSelected++] = pMarked;
            }
        }
        nBit >>= 1;
    }
    pThis->nSelected = nSelected;
    Item_1409FFB70** ppSelected = pThis->ppSelected;
    for (int i = 1; i < (int)nSelected; ++i)
    {
        Item_1409FFB70* pCurrent = ppSelected[i];
        for (long long j = i - 1; j >= 0; --j)
        {
            if (ppSelected[j]->nKey < pCurrent->nKey)
                break;
            ppSelected[j + 1] = ppSelected[j];
            ppSelected[j] = pCurrent;
        }
    }
}
