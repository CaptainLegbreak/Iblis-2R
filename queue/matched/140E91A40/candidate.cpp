typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

__forceinline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, 0);
            else
                sub_0000000140771F10(pMemory, 0);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

// A growable array of 1-byte elements: grown by half plus 8 when full.
struct Arg0_L { unsigned int v; };   // non-original wrapper of one argument
struct Array_140E91A40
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

    bool sub_0000000140E91A40(Arg0_L);
};

// Sets the array's size, growing its storage when it has to; new elements are not set. False when memory runs out.
// 0x0000000140E91A40
bool Array_140E91A40::sub_0000000140E91A40(Arg0_L a0_L)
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
