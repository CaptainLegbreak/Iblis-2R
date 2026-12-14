struct Entry_141439240
{
    int nKey;                       // +0x00
    unsigned int nOffset;           // +0x04: from the start of the table
};

struct Table_141439240
{
    int nCount;                     // 0x00
    Entry_141439240 aEntries[1];    // 0x04
};

struct Archive_141439240
{
    void* pUnknown;                 // 0x00
    void* pDefault;                 // 0x08
    Table_141439240* pTable;        // 0x10
};

int sub_0000000141438F50(const char* pName, Table_141439240* pTable, Entry_141439240* pEntries, int nCount);   // 0x0000000141438F50

// Finds the named entry; returns its data and writes its size (-1 for the last entry, whose size is open-ended).
// 0x0000000141439240
void* sub_0000000141439240(Archive_141439240* pArchive, const char* pName, int* pSize)
{
    Table_141439240* pTable = pArchive->pTable;
    if (pTable)
    {
        int nIndex = sub_0000000141438F50(pName, pTable, pTable->aEntries, pTable->nCount);
        if (nIndex >= 0)
        {
            Entry_141439240* pEntry = &pTable->aEntries[nIndex];
            if (nIndex + 1 < pTable->nCount)
                *pSize = (int)(pEntry[1].nOffset - pEntry->nOffset);
            else
                *pSize = -1;
            return (char*)pTable + pEntry->nOffset;
        }
        return nullptr;
    }
    return pArchive->pDefault;
}
