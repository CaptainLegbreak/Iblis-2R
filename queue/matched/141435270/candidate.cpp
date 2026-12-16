struct Entry_141435270
{
    int nKey;                       // 0x00, negative when the slot is free
    unsigned char aUnknown04[0x14];
};

struct Table_141435270
{
    Entry_141435270* pEntries;      // 0x00
    unsigned char aUnknown08[0x2C];
    int nCount;                     // 0x34
};

// Steps to the next used entry after *pIndex; stores its index and returns it, or returns null.
// 0x0000000141435270
Entry_141435270* sub_0000000141435270(Table_141435270* pThis, int* pIndex)
{
    for (int i = *pIndex + 1; i < pThis->nCount; ++i)
    {
        if (pThis->pEntries[i].nKey >= 0)
        {
            *pIndex = i;
            return &pThis->pEntries[i];
        }
    }
    return nullptr;
}
