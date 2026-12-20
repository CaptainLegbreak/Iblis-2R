// Releases an array of 0x20-byte entries: frees each entry's buffer (at +0x08) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F54210(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140F54210
{
    void* pUnknown00;   // 0x00
    void* pBuffer;      // 0x08
    char aPad10[0x10];  // 0x10
};

struct Array_140F54210
{
    Entry_140F54210* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140F54210
void sub_0000000140F54210(Array_140F54210* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140F54210* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140F54210* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140F54210(pEntry->pBuffer);
                pEntry->pBuffer = nullptr;
            }
        }
    }
    if (pArray->pEntries)
    {
        Free_140F54210(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}
