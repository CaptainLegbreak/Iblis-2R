// Releases an array of 16-byte entries: frees each entry's buffer (at +0x00) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140EE3690(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_140EE3690
{
    void* pBuffer;      // 0x00
    char aPad08[8];     // 0x08
};

struct Array_140EE3690
{
    Entry_140EE3690* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140EE3690
void sub_0000000140EE3690(Array_140EE3690* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140EE3690* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140EE3690* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140EE3690(pEntry->pBuffer);
                pEntry->pBuffer = nullptr;
            }
        }
    }
    if (pArray->pEntries)
    {
        Free_140EE3690(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}
