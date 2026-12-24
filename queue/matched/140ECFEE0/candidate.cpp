// Releases an array of 0x20-byte entries: frees each entry's buffer (at +0x08) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140ECFEE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_140ECFEE0
{
    void* pUnknown00;   // 0x00
    void* pBuffer;      // 0x08
    char aPad10[0x10];  // 0x10
};

struct Array_140ECFEE0
{
    Entry_140ECFEE0* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140ECFEE0
void sub_0000000140ECFEE0(Array_140ECFEE0* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140ECFEE0* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140ECFEE0* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140ECFEE0(pEntry->pBuffer);
                pEntry->pBuffer = nullptr;
            }
        }
    }
    if (pArray->pEntries)
    {
        Free_140ECFEE0(pArray->pEntries);
        pArray->pEntries = nullptr;
    }
}
