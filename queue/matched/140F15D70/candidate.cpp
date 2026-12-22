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
                g_0000000141DE7278(pMemory, 0);
            else
                sub_00000001407E3030(pMemory, 0);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

// A growable array of 1-byte elements: grown by half plus 8 when full.
struct Arg0_L { unsigned int v; };   // non-original wrapper of one argument
struct Array_140F15D70
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount);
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

    bool sub_0000000140F15D70(Arg0_L);
};

// Sets the array's size, growing its storage when it has to; new elements are not set. False when memory runs out.
// 0x0000000140F15D70
bool Array_140F15D70::sub_0000000140F15D70(Arg0_L a0_L)
{
    if (a0_L.v > nSize)
    {
        if (!nCapacity)
        {
            if (!SetCapacity(a0_L.v))
                return false;
        }
        else if (a0_L.v > nCapacity && !Grow(a0_L.v))
            return false;
    }
    nSize = a0_L.v;
    return true;
}
