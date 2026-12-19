struct Entry_140BEA710
{
    long long aData[0x46];                  // 0x230 bytes
};

struct List_140BEA710
{
    unsigned int nCount;                    // 0x00
    Entry_140BEA710 aEntries[0x100];        // 0x08
};

// Appends a copy of the entry to the list; returns whether the list still has room.
// 0x0000000140BEA710
bool sub_0000000140BEA710(const Entry_140BEA710* pEntry, List_140BEA710* pList)
{
    if (!pList)
        return false;
    pList->aEntries[pList->nCount] = *pEntry;
    ++pList->nCount;
    return pList->nCount < 0x100;
}
