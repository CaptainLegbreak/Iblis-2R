typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_14107ADA0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_14107ADA0
{
    void* pData;                            // 0x00
    char pad08[0x10];
};

struct Owner_14107ADA0
{
    void* p;
};

#pragma pack(push, 4)
struct EntryArray_14107ADA0
{
    Entry_14107ADA0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

inline void FreeEntries_14107ADA0(EntryArray_14107ADA0* pArray)
{
    unsigned int n = pArray->nCount;
    Entry_14107ADA0* pEnd = pArray->pEntries + n;
    for (long long i = -(int)n; i < 0; ++i)
    {
        Entry_14107ADA0* pEntry = &pEnd[i];
        if (pEntry->pData)
        {
            FreeMemory_14107ADA0(pEntry->pData);
            pEntry->pData = nullptr;
        }
    }
    pArray->nCount = 0;
    if (pArray->pEntries)
    {
        FreeMemory_14107ADA0(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}

struct Table_14107ADA0
{
    Owner_14107ADA0 tOwner;                 // 0x00
    void* pData;                            // 0x08
    int nSize;                              // 0x10
    int nUsed;                              // 0x14
    int nCapacity;                          // 0x18
    int pad1C;
    EntryArray_14107ADA0 tEntries;          // 0x20
    long long nSpan;                        // 0x2C
};
#pragma pack(pop)

inline void FreeData_14107ADA0(Table_14107ADA0* pThis)
{
    pThis->nSize = 0;
    if (pThis->pData)
    {
        FreeMemory_14107ADA0(pThis->pData);
        pThis->pData = nullptr;
    }
    pThis->nUsed = 0;
    pThis->nCapacity = 0;
}

// Frees the data block, every entry's data and the entry array, and clears the table.
// 0x000000014107ADA0
Owner_14107ADA0 sub_000000014107ADA0(Table_14107ADA0* pThis)
{
    FreeData_14107ADA0(pThis);
    FreeEntries_14107ADA0(&pThis->tEntries);
    pThis->nSpan = 0;
    Owner_14107ADA0 tEmpty;
    *(void* volatile*)&tEmpty.p = nullptr;
    pThis->tOwner = tEmpty;
    return tEmpty;
}
