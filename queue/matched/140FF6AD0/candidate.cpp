typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140FF6AD0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140FF6AD0
{
    void* pData;   // 0x00
    char pad08[0x10];
};

struct Owner_140FF6AD0
{
    void* p;
};

#pragma pack(push, 4)
struct EntryArray_140FF6AD0
{
    Entry_140FF6AD0* pEntries;   // 0x00
    unsigned int nCount;   // 0x08
};

inline void FreeEntries_140FF6AD0(EntryArray_140FF6AD0* pArray)
{
    unsigned int n = pArray->nCount;
    Entry_140FF6AD0* pEnd = pArray->pEntries + n;
    for (long long i = -(int)n; i < 0; ++i)
    {
        Entry_140FF6AD0* pEntry = &pEnd[i];
        if (pEntry->pData)
        {
            FreeMemory_140FF6AD0(pEntry->pData);
            pEntry->pData = nullptr;
        }
    }
    pArray->nCount = 0;
    if (pArray->pEntries)
    {
        FreeMemory_140FF6AD0(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}

struct Table_140FF6AD0
{
    Owner_140FF6AD0 tOwner;   // 0x00
    void* pData;   // 0x08
    int nSize;   // 0x10
    int nUsed;   // 0x14
    int nCapacity;   // 0x18
    int pad1C;
    EntryArray_140FF6AD0 tEntries;   // 0x20
    long long nSpan;   // 0x2C
};
#pragma pack(pop)

inline void FreeData_140FF6AD0(Table_140FF6AD0* pThis)
{
    pThis->nSize = 0;
    if (pThis->pData)
    {
        FreeMemory_140FF6AD0(pThis->pData);
        pThis->pData = nullptr;
    }
    pThis->nUsed = 0;
    pThis->nCapacity = 0;
}

// Frees the data block, every entry's data and the entry array, and clears the table.
// 0x0000000140FF6AD0
Owner_140FF6AD0 sub_0000000140FF6AD0(Table_140FF6AD0* __restrict pThis)
{
    FreeData_140FF6AD0(pThis);
    FreeEntries_140FF6AD0(&pThis->tEntries);
    pThis->nSpan = 0;
    Owner_140FF6AD0 tEmpty;
    *(void* volatile*)&tEmpty.p = nullptr;
    pThis->tOwner = tEmpty;
    return tEmpty;
}
