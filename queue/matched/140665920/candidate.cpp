struct Entry_140665920
{
    const char* szName;                     // 0x00
    char unk0x08[0x30 - 0x08];
};

struct Table_140665920
{
    char unk0x00[0x10];
    Table_140665920* pNext;                 // 0x10
    Entry_140665920* pEntries;              // 0x18
    int nCount;                             // 0x20
};

static inline bool StrEqual_140665920(const char* a, const char* b)
{
    int c1 = (unsigned char)*a++;
    auto value = (unsigned char)*b++;
    int c2 = value;
    while (c1 && c1 == c2)
    {
        c1 = (unsigned char)*a++;
        c2 = (unsigned char)*b++;
    }
    return c1 == c2;
}

// Looks a name up in a chain of tables and returns its entry, or null.
// 0x0000000140665920
Entry_140665920* sub_0000000140665920(Table_140665920* pTable, const char* szName)
{
    do
    {
        for (int i = 0; i < pTable->nCount; ++i)
        {
            if (StrEqual_140665920(pTable->pEntries[i].szName, szName))
                return &pTable->pEntries[i];
        }
        pTable = pTable->pNext;
    } while (pTable);
    return nullptr;
}
