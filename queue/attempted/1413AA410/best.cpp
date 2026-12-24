struct Entry_1413AA410
{
    int nKey;                       // +0x00
    unsigned int nOffset;           // +0x04: from the start of the table
};

struct Table_1413AA410
{
    int nCount;                     // 0x00
    Entry_1413AA410 aEntries[1];    // 0x04
};

struct Archive_1413AA410
{
    void* pUnknown;                 // 0x00
    void* pDefault;                 // 0x08
    Table_1413AA410* pTable;        // 0x10
};

int sub_00000001413AA120(const char* pName, Table_1413AA410* pTable, Entry_1413AA410* pEntries, int nCount);   // 0x00000001413AA120

// Finds the named entry; returns its data and writes its size (-1 for the last entry, whose size is open-ended).
// 0x00000001413AA410
void* sub_00000001413AA410(Archive_1413AA410* pArchive, const char* pName, int* pSize)
{
    Table_1413AA410* pTable = pArchive->pTable;
    if (pTable)
    {
        int nIndex = sub_00000001413AA120(pName, pTable, pTable->aEntries, pTable->nCount);
        if (nIndex >= 0)
        {
            Entry_1413AA410* pEntry = &pTable->aEntries[nIndex];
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
