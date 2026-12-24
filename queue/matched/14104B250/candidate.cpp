typedef void* (*AllocHook_140772820)(unsigned long long, unsigned long long, int);
typedef void (*Free_00000001405A5060)(void*, int);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

inline void* Alloc_14104B250(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

inline void Free_14104B250(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// An index list kept as 16-bit or 32-bit indices (flag 4 set: 16-bit).
struct Indices_14104B250
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    char pad0C[4];
    unsigned int nFlags;                    // 0x10

    bool SetIndexSize(int nSize);
};

// Converts the indices to 2 or 4 bytes each; returns false when the size is not supported or the copy can't be made.
// 0x000000014104B250
bool Indices_14104B250::SetIndexSize(int nSize)
{
    int nCurrent = (nFlags & 4) ? 2 : 4;
    if (nCurrent == nSize)
        return true;
    if (!nCount)
    {
        nFlags &= ~4u;
        if (nSize == 2)
            nFlags |= 4;
        return true;
    }
    if (!(nFlags & 4))
    {
        if (nSize != 2)
            return false;
        unsigned long long nBytes = (unsigned long long)nCount * nSize * nSize;
        if (!nBytes)
            return false;
        unsigned short* pNew = (unsigned short*)Alloc_14104B250(nBytes, 0x10);
        if (!pNew)
            return false;
        const unsigned int* pSource = (const unsigned int*)pData;
        for (unsigned int i = 0; i < nCount; ++i)
            pNew[i] = (unsigned short)pSource[i];
        if (pData)
            Free_14104B250(pData);
        nFlags |= 4;
        pData = pNew;
        return true;
    }
    if (nSize != 4)
        return false;
    unsigned long long nBytes = (unsigned long long)nCount * nSize * nSize;
    if (!nBytes)
        return false;
    unsigned int* pNew = (unsigned int*)Alloc_14104B250(nBytes, 0x10);
    if (!pNew)
        return false;
    const unsigned short* pSource = (const unsigned short*)pData;
    for (unsigned int i = 0; i < nCount; ++i)
        pNew[i] = pSource[i];
    if (pData)
        Free_14104B250(pData);
    nFlags &= ~4u;
    pData = pNew;
    return true;
}
