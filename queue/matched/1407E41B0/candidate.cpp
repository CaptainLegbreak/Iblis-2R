typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_1407E41B0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_1407E41B0
{
    char pad00[0x10];
    void* pData;                            // 0x10
    char pad18[0x18];
};

struct EntryArray_1407E41B0
{
    Entry_1407E41B0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

// Frees each entry's data and then the entry array.
// 0x00000001407E41B0
void sub_00000001407E41B0(EntryArray_1407E41B0* pThis)
{
    if (!pThis->pEntries)
        return;
    for (unsigned int i = 0; i < pThis->nCount; ++i)
    {
        Entry_1407E41B0* pEntry = &pThis->pEntries[i];
        if (pEntry->pData)
        {
            FreeMemory_1407E41B0(pEntry->pData);
            pEntry->pData = nullptr;
        }
    }
    if (pThis->pEntries)
        FreeMemory_1407E41B0(pThis->pEntries);
    pThis->pEntries = nullptr;
}
