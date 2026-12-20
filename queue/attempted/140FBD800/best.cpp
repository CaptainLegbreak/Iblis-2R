typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

inline void Free(void* pMemory, int nFlags)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}

struct Entry_140FBD800
{
    void* pKey;                             // 0x00
    void* pOwned;                           // 0x08

    ~Entry_140FBD800()
    {
        if (pOwned)
            Free(pOwned, 2);
        pOwned = nullptr;
    }
};

struct Array_140FBD800
{
    Entry_140FBD800* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// Destroys every entry (freeing what each owns) and frees the array's storage.
// 0x0000000140FBD800
void sub_0000000140FBD800(Array_140FBD800* pArray)
{
    if (!pArray->pData)
        return;
    int nDelta = (int)(0 - pArray->nCount);
    if (nDelta < 0)
    {
        Entry_140FBD800* p = pArray->pData + pArray->nCount + nDelta;
        for (long long i = -(long long)nDelta; i; --i, ++p)
            p->~Entry_140FBD800();
    }
    if (pArray->pData)
    {
        Free(pArray->pData, 0);
        pArray->pData = nullptr;
    }
}
