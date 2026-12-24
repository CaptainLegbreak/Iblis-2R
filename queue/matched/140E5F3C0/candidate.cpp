// Releases an array of 16-byte entries: frees each entry's buffer (at +0x00) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140E5F3C0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140E5F3C0
{
    void* pBuffer;      // 0x00
    char aPad08[8];     // 0x08
};

struct Array_140E5F3C0
{
    Entry_140E5F3C0* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140E5F3C0
void sub_0000000140E5F3C0(Array_140E5F3C0* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140E5F3C0* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140E5F3C0* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140E5F3C0(pEntry->pBuffer);
                pEntry->pBuffer = nullptr;
            }
        }
    }
    if (pArray->pEntries)
    {
        Free_140E5F3C0(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}
