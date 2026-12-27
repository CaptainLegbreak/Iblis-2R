// Finds the two sound names for a class, a kind and a level: the entry of the first table that covers all three, or
// the table's own defaults; whatever the first table leaves empty comes from the second one.
struct String_14059ABB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0xA8];
};

struct ShortString_14059ABB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x40];
};

struct Entry_14059ABB0
{
    int nClassMask;                         // 0x00
    int nKindMask;                          // 0x04
    int nLevelMask;                         // 0x08
    char _unk0x0C[0x4];
    String_14059ABB0 tFirst;                // 0x10
    ShortString_14059ABB0 tSecond;          // 0xC8
};

struct Table_14059ABB0
{
    Entry_14059ABB0* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    char _unk0x10[0x8];
    String_14059ABB0 tFirst;                // 0x18
    String_14059ABB0 tSecond;               // 0xD0
};

inline bool IsEmpty(const char* sz)
{
    return !sz || !*sz;
}

inline int GetClassBit(int nClass)
{
    return nClass == 13 ? 0 : nClass;
}

__forceinline void FindNames(const Table_14059ABB0* pTable, int nClass, int nKind, int nLevel, const char** pszFirst, const char** pszSecond)
{
    *pszFirst = pTable->tFirst.pData;
    *pszSecond = pTable->tSecond.pData;
    const int nBit = GetClassBit(nClass);
    const Entry_14059ABB0* pEnd = pTable->pEntries + pTable->nEntries;
    for (const Entry_14059ABB0* pEntry = pTable->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nClassMask & 1 << nBit && pEntry->nKindMask & 1 << nKind && pEntry->nLevelMask & 1 << nLevel)
        {
            if (pEntry->tFirst.nSize)
                *pszFirst = pEntry->tFirst.pData;
            if (pEntry->tSecond.nSize)
                *pszSecond = pEntry->tSecond.pData;
            break;
        }
    }
}

// 0x000000014059ABB0
void sub_000000014059ABB0(const Table_14059ABB0* pTable, const Table_14059ABB0* pDefaults, int nClass, int nKind, int nLevel, const char** pszFirst, const char** pszSecond)
{
    FindNames(pTable, nClass, nKind, nLevel, pszFirst, pszSecond);
    if (IsEmpty(*pszFirst) || IsEmpty(*pszSecond))
    {
        const char* szFirst = nullptr;
        const char* szSecond = nullptr;
        FindNames(pDefaults, nClass, nKind, nLevel, &szFirst, &szSecond);
        if (IsEmpty(*pszFirst))
            *pszFirst = szFirst;
        if (IsEmpty(*pszSecond))
            *pszSecond = szSecond;
    }
}
