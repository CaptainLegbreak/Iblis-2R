typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

__forceinline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 64, 0);
    return sub_00000001407E2E00(pMemory, nSize, 64, 0);
}

// A growable array of 12-byte elements: grown by half plus 8 when full.
struct Array_140F09F60
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * 12);
        if (!pNew)
            return false;
        pData = pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline bool Grow(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return SetCapacity(nGrow);
    }

    __forceinline bool Reserve(unsigned int nCount)
    {
        if (!nCapacity)
            return SetCapacity(nCount);
        if (nCount <= nCapacity)
            return true;
        return Grow(nCount);
    }

    bool sub_0000000140F09F60(unsigned int nCount);
};

// Sets the array's size, growing its storage when it has to; new elements are not set. False when memory runs out.
// 0x0000000140F09F60
bool Array_140F09F60::sub_0000000140F09F60(unsigned int nCount)
{
    if (nCount > nSize)
    {
        if (!nCapacity)
        {
            if (!SetCapacity(nCount))
                return false;
        }
        else if (nCount > nCapacity && !Grow(nCount))
            return false;
    }
    nSize = nCount;
    return true;
}
