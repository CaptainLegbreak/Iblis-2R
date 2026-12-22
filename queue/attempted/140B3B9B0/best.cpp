inline bool StrEqual_140B3B9B0(const char* a, const char* b)
{
    int c1 = (unsigned char)a[0];
    int c2 = (unsigned char)b[0];
    for (unsigned long long i = 1; c1; ++i)
    {
        if (c1 != c2)
            return false;
        c1 = (unsigned char)a[i];
        c2 = (unsigned char)b[i];
    }
    return c1 == c2;
}

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Entry_140B3B9B0
{
    const char* pName;              // 0x00
    char aUnknown08[8];
    bool bEnabled;                  // 0x10
    char aUnknown11[0xb0 - 0x11];

    const char* Name() const { return pName ? pName : g_00000001415F6C40; }
};

struct Table_140B3B9B0
{
    char aUnknown00[0x20];
    Entry_140B3B9B0* pEntries;      // 0x20
    unsigned int nCount;            // 0x28
};

// Finds the first enabled entry with the given name. With no name, every entry must share the first entry's name,
// and the last enabled one is returned.
// 0x0000000140B3B9B0
Entry_140B3B9B0* sub_0000000140B3B9B0(Table_140B3B9B0* pTable, const char* pName)
{
    unsigned int nCount = pTable->nCount;
    if (!nCount)
        return nullptr;
    Entry_140B3B9B0* pResult = nullptr;
    if (pName && *pName)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry_140B3B9B0* pEntry = &pTable->pEntries[i];
            if (pEntry->bEnabled && StrEqual_140B3B9B0(pEntry->Name(), pName))
                return pEntry;
        }
        return pResult;
    }
    const char* pFirst = pTable->pEntries[0].Name();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Entry_140B3B9B0* pEntry = &pTable->pEntries[i];
        if (!StrEqual_140B3B9B0(pEntry->Name(), pFirst))
            return nullptr;
        if (pEntry->bEnabled)
            pResult = pEntry;
    }
    return pResult;
}
