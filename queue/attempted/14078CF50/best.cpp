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

// A growable array that keeps its first 3 elements inside itself.
struct SmallArray_14077EED0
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
        unsigned char aInline[3 * sizeof(Element) + 3];
    };

    __forceinline Element* Inline() { return (Element*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Element* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_000000014077EED0(unsigned int nNew);

    // Makes room for nNew elements, growing by half again plus 8 when it must grow.
    __forceinline bool Reserve(unsigned int nNew, bool bHeap)
    {
        unsigned int nCapacity = bHeap ? tHeap.nCapacity : 3;
        if (nCapacity == 0)
            return sub_000000014077EED0(nNew);
        if (nNew <= nCapacity)
            return true;
        if (nNew <= 3 && !bHeap)
            return true;
        unsigned int nGrow = nNew + 8 + nNew / 2;
        if (nGrow < nNew)
            return false;
        return sub_000000014077EED0(nGrow);
    }
    // Sets the count to nNew, zeroing any new elements; nOldRaw is the count and flag read before.
    __forceinline void Resize(unsigned int nNew, unsigned int nOldRaw)
    {
        unsigned int nOld = nOldRaw & 0x7FFFFFFF;
        if (nNew <= nOld || Reserve(nNew, (nOldRaw >> 31) != 0))
            nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew;
        for (unsigned int i = nOld; i < nNew; ++i)
            ((unsigned int*)Elements())[i] = 0;
    }
};


// A set of small indices kept as a bit array, with how many are set and the lowest and highest index.
struct BitSet_14078CF50
{
    int nCount;                         // 0x00
    unsigned int nRange;                // 0x04: lowest index in the low 16 bits, highest in the high 16
    SmallArray_14077EED0 tWords;        // 0x08

    void Add(unsigned int nIndex);
};

// Sets bit nIndex: counts it and widens the range when it was clear, growing the array to reach it.
// 0x000000014078CF50
void BitSet_14078CF50::Add(unsigned int nIndex)
{
    unsigned int nWord = nIndex >> 5;
    unsigned int nRaw = tWords.nCountAndFlag;
    unsigned int nWords = nRaw & 0x7FFFFFFF;
    if (nWord < nWords && (((unsigned int*)((nRaw & 0x80000000) ? tWords.tHeap.pElements : tWords.Inline()))[nWord] & (1u << (nIndex & 31))))
        return;
    ++nCount;
    unsigned int nOld = nRange;
    unsigned int nLowest = nIndex < (nOld & 0xFFFF) ? nIndex : (nOld & 0xFFFF);
    unsigned int nHighest = (nOld >> 16) > nIndex ? (nOld >> 16) : nIndex;
    nRange = nLowest | (nHighest << 16);
    if (nWord >= nWords)
        tWords.Resize(nWord + 1, nRaw);
    ((unsigned int*)tWords.Elements())[nWord] |= 1u << (nIndex & 31);
}
