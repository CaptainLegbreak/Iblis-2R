typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140773090(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140773090
{
    char pad00[0x10];
    void* pData;                            // 0x10
    char pad18[0x18];
};

struct EntryArray_140773090
{
    Entry_140773090* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

// Frees each entry's data and then the entry array.
// 0x0000000140773090
void sub_0000000140773090(EntryArray_140773090* pThis)
{
    if (!pThis->pEntries)
        return;
    for (unsigned int i = 0; i < pThis->nCount; ++i)
    {
        Entry_140773090* pEntry = &pThis->pEntries[i];
        if (pEntry->pData)
        {
            FreeMemory_140773090(pEntry->pData);
            pEntry->pData = nullptr;
        }
    }
    if (pThis->pEntries)
        FreeMemory_140773090(pThis->pEntries);
    pThis->pEntries = nullptr;
}
