struct Entry_140B6FB20
{
    long long aData[0x46];                  // 0x230 bytes
};

struct List_140B6FB20
{
    unsigned int nCount;                    // 0x00
    Entry_140B6FB20 aEntries[0x100];        // 0x08
};

// Appends a copy of the entry to the list; returns whether the list still has room.
// 0x0000000140B6FB20
bool sub_0000000140B6FB20(const Entry_140B6FB20* pEntry, List_140B6FB20* pList)
{
    if (!pList)
        return false;
    pList->aEntries[pList->nCount] = *pEntry;
    ++pList->nCount;
    return pList->nCount < 0x100;
}
