struct Pair_14107B220
{
    char aData[0x10];
};

struct Table_14107B220
{
    unsigned int nHeaderCount;              // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x10 - 0x08];
    Pair_14107B220 aPairs[1];               // 0x10
};

struct Source_14107B220
{
    char unk0x00[0x78];
    void* pArg;                             // 0x78
};

struct Entry_14107B220
{
    char unk0x00[0x28];
    Table_14107B220* pTable;                // 0x28
    char unk0x30[0x38 - 0x30];
    int nState;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Source_14107B220* pSource;              // 0x40
};

struct Owner_14107B220
{
    char unk0x000[0x1D8];
    Entry_14107B220*** pPages;              // 0x1D8
};

void sub_0000000140F05310(Entry_14107B220* pEntry, void* pArg);   // 0x0000000140F05310

__forceinline Entry_14107B220* GetEntry_14107B220(Owner_14107B220* pOwner, int nId)
{
    if (nId >= 0)
    {
        Entry_14107B220* pEntry = pOwner->pPages[(unsigned int)nId >> 9][nId & 0x1FF];
        if (pEntry)
            return pEntry;
    }
    return nullptr;
}

__forceinline Table_14107B220* GetTable_14107B220(Entry_14107B220* pEntry)
{
    if (!pEntry->pTable)
    {
        if (pEntry->nState < 0)
            return nullptr;
        sub_0000000140F05310(pEntry, pEntry->pSource->pArg);
    }
    return pEntry->pTable;
}

// Looks up an entry by id in the paged table, loading its data table on first use, and returns
// the value stored at nIndex, or null when the table is missing or the index is out of range.
// 0x000000014107B220
void* sub_000000014107B220(Owner_14107B220* pOwner, int nId, unsigned int nIndex)
{
    Entry_14107B220* pEntry = GetEntry_14107B220(pOwner, nId);
    Table_14107B220* pTable = GetTable_14107B220(pEntry);
    if (!pTable)
        return nullptr;
    char* pBase = (char*)pTable + (unsigned long long)pTable->nHeaderCount * 16;
    if (pTable->nCount > nIndex)
        return ((void**)(pBase + 0x10))[nIndex];
    return nullptr;
}
