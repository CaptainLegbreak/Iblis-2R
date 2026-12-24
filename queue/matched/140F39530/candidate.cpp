// Releases an array of 0x10-byte entries: frees each entry's buffer (at +0x08) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F39530(void* pMemory, int nFlags)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, nFlags);
    else
        sub_0000000140771F10(pMemory, nFlags);
}

struct Entry_140F39530
{
    void* pUnknown00;   // 0x00
    void* pBuffer;      // 0x08
};

struct Array_140F39530
{
    Entry_140F39530* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140F39530
void sub_0000000140F39530(Array_140F39530* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140F39530* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140F39530* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140F39530(pEntry->pBuffer, 2);
            }
            pEntry->pBuffer = nullptr;
        }
    }
    if (pArray->pEntries)
    {
        Free_140F39530(pArray->pEntries, 0);
        pArray->pEntries = nullptr;
    }
}
