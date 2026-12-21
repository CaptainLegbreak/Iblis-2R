// Releases an array of 0x10-byte entries: frees each entry's buffer (at +0x08) through the installed free hook or
// the default free and clears it, then frees the array itself and clears the pointer.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140FBD800(void* pMemory, int nFlags)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}

struct Entry_140FBD800
{
    void* pUnknown00;   // 0x00
    void* pBuffer;      // 0x08
};

struct Array_140FBD800
{
    Entry_140FBD800* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// 0x0000000140FBD800
void sub_0000000140FBD800(Array_140FBD800* pArray)
{
    if (pArray->pEntries)
    {
        int nDelta = 0 - (int)pArray->nCount;
        Entry_140FBD800* pEnd = &pArray->pEntries[pArray->nCount];
        for (long long j = nDelta; j < 0; ++j)
        {
            Entry_140FBD800* pEntry = &pEnd[j];
            if (pEntry->pBuffer)
            {
                Free_140FBD800(pEntry->pBuffer, 2);
            }
            pEntry->pBuffer = nullptr;
        }
    }
    if (pArray->pEntries)
    {
        Free_140FBD800(pArray->pEntries, 0);
        pArray->pEntries = nullptr;
    }
}
