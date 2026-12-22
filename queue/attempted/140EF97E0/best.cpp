extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern int g_0000000141D38140;   // 0x0000000141D38140

// The entry an exhausted iterator holds: no context and no callback.
extern void* g_0000000142621A98;   // 0x0000000142621A98
extern void* g_0000000142621AA0;   // 0x0000000142621AA0

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// One registered callback: its context and the function.
struct Entry_140EF97E0
{
    void* pContext;                         // 0x00
    void* pCallback;                        // 0x08
    Entry_140EF97E0() : pContext(0), pCallback(0) {}
    Entry_140EF97E0& operator=(const Entry_140EF97E0& tOther)
    {
        pCallback = tOther.pCallback;
        pContext = tOther.pContext;
        return *this;
    }
};

// A growable array that keeps its first 16 elements inside itself.
struct SmallArray_1407F3920
{
    struct Heap
    {
        Entry_140EF97E0* pElements;               // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[16 * sizeof(Entry_140EF97E0) + 7];
    };

    __forceinline Entry_140EF97E0* Inline() { return (Entry_140EF97E0*)(((unsigned long long)aInline + 7) & ~7ull); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline unsigned int Capacity() const { return IsHeap() ? tHeap.nCapacity : 16; }
    __forceinline Entry_140EF97E0* Elements() { return (int)nCountAndFlag < 0 ? tHeap.pElements : Inline(); }

    bool sub_00000001407F3920(unsigned int nNew);   // 0x00000001407F3920

    __forceinline unsigned int Find(const Entry_140EF97E0& tEntry)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Entry_140EF97E0* pElements = Elements();
            if (pElements[i].pContext == tEntry.pContext && pElements[i].pCallback == tEntry.pCallback)
                return i;
        }
        return g_0000000141D38140;
    }
    __forceinline void PushBack(const Entry_140EF97E0& tEntry)
    {
        unsigned int nCount = Count();
        if (nCount >= Capacity())
        {
            unsigned int nNeeded = nCount + 1;
            if (nNeeded > 16 || IsHeap())
            {
                unsigned int nGrown = nNeeded + 8 + (nNeeded >> 1);
                if (nGrown < nNeeded || !sub_00000001407F3920(nGrown))
                    return;
            }
        }
        nCountAndFlag = (nCountAndFlag & 0x80000000) | (nCount + 1);
        Entry_140EF97E0* pSlot = new (&Elements()[nCount]) Entry_140EF97E0();
        if (pSlot)
            *pSlot = tEntry;
    }
};

// The registered callbacks.
struct Set_140EF97E0
{
    Entry_140EF97E0* pEntries;                    // 0x00
    unsigned int nCount;                    // 0x08
    char _pad0C[0x14 - 0x0C];
    unsigned int nVersion;                  // 0x14
};

// Walks the set once, remembering which entries it has already handed out so that it can resume after the set changes.
struct Iterator_140EF97E0
{
    Set_140EF97E0* pSet;                          // 0x00
    SmallArray_1407F3920 tVisited;          // 0x08
    Entry_140EF97E0 tCurrent;                     // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C
};

// Moves to the next entry that has not been handed out yet; false when there is none.
// 0x0000000140EF97E0
bool sub_0000000140EF97E0(Iterator_140EF97E0* pIt)
{
    pIt->tCurrent.pCallback = 0;
    pIt->tCurrent.pContext = 0;
    _ReadWriteBarrier();
    unsigned int nVersion = pIt->pSet->nVersion;
    unsigned int nCount = pIt->pSet->nCount;
    if (pIt->nVersion != nVersion)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry_140EF97E0* pEntry = &pIt->pSet->pEntries[i];
            if (pIt->tVisited.Find(*pEntry) == g_0000000141D38140)
            {
                pIt->tCurrent = *pEntry;
                pIt->nIndex = i;
                break;
            }
        }
    }
    else if (pIt->nIndex < nCount)
    {
        pIt->tCurrent = pIt->pSet->pEntries[pIt->nIndex];
    }
    if (pIt->tCurrent.pContext == g_0000000142621A98 && pIt->tCurrent.pCallback == g_0000000142621AA0)
        return false;
    pIt->tVisited.PushBack(pIt->tCurrent);
    ++pIt->nIndex;
    return true;
}
