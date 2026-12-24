typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs it stands in for the allocation hook, with the hook's arguments
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void FreeMemory_14077D620(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
__forceinline void* AllocMemory_14077D620(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}
__forceinline void* ReallocMemory_14077D620(void* pMemory, unsigned long long nSize)
{
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}
__forceinline void CopyBytes_14077D620(void* pTo, const void* pFrom, unsigned int nCount)
{
    unsigned char* pDest = (unsigned char*)pTo;
    const unsigned char* pSource = (const unsigned char*)pFrom;
    unsigned long long nSize = (unsigned long long)nCount * 0x4;
    for (unsigned long long i = 0; i < nSize; ++i)
        pDest[i] = pSource[i];
}

// A growable array that keeps its first 128 elements inside itself.
struct SmallArray_140782170
{
    struct Element
    {
        unsigned char aData[0x4];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[128 * sizeof(Element) + 3];
    };

    __forceinline Element* Inline() { return (Element*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Element* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_0000000140782170(unsigned int nNew);
};

// Moves the elements to storage for nNew of them: back inside when they fit, otherwise on the heap.
// 0x0000000140782170
bool SmallArray_140782170::sub_0000000140782170(unsigned int nNew)
{
    unsigned int nOld = nCountAndFlag;
    bool bHeap = (nOld >> 31) != 0;
    if (nNew <= 128)
    {
        if (bHeap)
        {
            Element* pOld = Elements();
            CopyBytes_14077D620(Inline(), pOld, Count());
            if (pOld)
                FreeMemory_14077D620(pOld);
            nCountAndFlag &= 0x7FFFFFFF;
        }
        return true;
    }
    unsigned long long nSize = (unsigned long long)nNew * sizeof(Element);
    Element* pNew;
    if (bHeap)
    {
        if (!nSize)
        {
            Element* pOld = Elements();
            if (pOld)
                FreeMemory_14077D620(pOld);
            nCountAndFlag &= 0x7FFFFFFF;
            return true;
        }
        pNew = (Element*)ReallocMemory_14077D620(Elements(), nSize);
        if (!pNew)
            return false;
    }
    else
    {
        void* pMemory = AllocMemory_14077D620(nSize);
        pNew = (Element*)pMemory;
        if (!pNew)
            return false;
        CopyBytes_14077D620(pMemory, Inline(), Count());
    }
    nCountAndFlag |= 0x80000000;
    tHeap.pElements = pNew;
    tHeap.nCapacity = nNew;
    return true;
}
