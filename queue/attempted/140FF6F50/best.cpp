struct Pair_140FF6F50
{
    char aData[0x10];
};

struct Table_140FF6F50
{
    unsigned int nHeaderCount;              // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x10 - 0x08];
    Pair_140FF6F50 aPairs[1];               // 0x10
};

struct Source_140FF6F50
{
    char unk0x00[0x78];
    void* pArg;                             // 0x78
};

struct Entry_140FF6F50
{
    char unk0x00[0x28];
    Table_140FF6F50* pTable;                // 0x28
    char unk0x30[0x38 - 0x30];
    int nState;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Source_140FF6F50* pSource;              // 0x40
};

struct Owner_140FF6F50
{
    char unk0x000[0x1D8];
    Entry_140FF6F50*** pPages;              // 0x1D8
};

void sub_0000000140E80FE0(Entry_140FF6F50* pEntry, void* pArg);   // 0x0000000140E80FE0

__forceinline Entry_140FF6F50* GetEntry_140FF6F50(Owner_140FF6F50* pOwner, int nId)
{
    if (nId >= 0)
    {
        Entry_140FF6F50* pEntry = pOwner->pPages[(unsigned int)nId >> 9][nId & 0x1FF];
        if (pEntry)
            return pEntry;
    }
    return nullptr;
}

__forceinline Table_140FF6F50* GetTable_140FF6F50(Entry_140FF6F50* pEntry)
{
    if (!pEntry->pTable)
    {
        if (pEntry->nState < 0)
            return nullptr;
        sub_0000000140E80FE0(pEntry, pEntry->pSource->pArg);
    }
    return pEntry->pTable;
}

// Looks up an entry by id in the paged table, loading its data table on first use, and returns
// the value stored at nIndex, or null when the table is missing or the index is out of range.
// 0x0000000140FF6F50
void* sub_0000000140FF6F50(Owner_140FF6F50* pOwner, int nId, unsigned int nIndex)
{
    Entry_140FF6F50* pEntry = GetEntry_140FF6F50(pOwner, nId);
    Table_140FF6F50* pTable = GetTable_140FF6F50(pEntry);
    if (!pTable)
        return nullptr;
    char* pBase = (char*)pTable + (unsigned long long)pTable->nHeaderCount * 16;
    if (pTable->nCount > nIndex)
        return ((void**)(pBase + 0x10))[nIndex];
    return nullptr;
}
