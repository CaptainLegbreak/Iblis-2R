
// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140EF88D0
{
    int nValue;
};
extern Index_140EF88D0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int: read as one, the compiler keeps it in eax as the original does

// A bound callback: an object and the function to call on it.
struct Callback_140EF88D0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140EF88D0() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140EF88D0(const Callback_140EF88D0& tOther) : pObject(nullptr), pfnCall(nullptr)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    __forceinline Callback_140EF88D0& operator=(const Callback_140EF88D0& tOther)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140EF88D0& tOther) const
    {
        return pObject == tOther.pObject && pfnCall == tOther.pfnCall;
    }
    __forceinline void Clear()
    {
        pfnCall = nullptr;
        pObject = nullptr;
    }
    bool IsEmpty() const;
};

extern Callback_140EF88D0 g_0000000142621A68;   // 0x0000000142621A68
__forceinline bool Callback_140EF88D0::IsEmpty() const { return *this == g_0000000142621A68; }

struct Place_140EF88D0 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140EF88D0) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140EF88D0) noexcept {}

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_1407F3920
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140EF88D0* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_00000001407F3920(unsigned int nNew);   // 0x00000001407F3920

    __forceinline bool IsHeap() const { return (unsigned char)(nCountAndFlag >> 31) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline void SetCount(unsigned int nNew) { nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew; }
    __forceinline unsigned int Capacity() const 
    {
        unsigned int nCapacity = 16;
        if (IsHeap())
            nCapacity = tHeap.nCapacity;
        return nCapacity;
    }
    __forceinline Callback_140EF88D0* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140EF88D0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline Index_140EF88D0 Find(const Callback_140EF88D0& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Callback_140EF88D0* pElements = Elements();
            if (pElements[i].pObject == tWanted.pObject && pElements[i].pfnCall == tWanted.pfnCall)
                return Index_140EF88D0{(int)i};
        }
        return g_0000000141D38140;
    }
    __forceinline Index_140EF88D0 Add(const Callback_140EF88D0& tNew)
    {
        unsigned int nOld = Count();
        if (nOld >= Capacity())
        {
            unsigned int nNeed = nOld + 1;
            if (nNeed > 16 || IsHeap())
            {
                unsigned int nGrown = nNeed + (nNeed >> 1) + 8;
                if (nGrown < nNeed || !sub_00000001407F3920(nGrown))
                    return g_0000000141D38140;
            }
        }
        SetCount(nOld + 1);
        new (Elements() + nOld, Place_140EF88D0()) Callback_140EF88D0(tNew);
        return Index_140EF88D0{(int)nOld};
    }
};

struct CallbackList_140EF88D0
{
    Callback_140EF88D0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    unsigned int nLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14
};

// Walks a callback list that may change while its callbacks run.
struct SetIterator_0000000140EF8030
{
    CallbackList_140EF88D0* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140EF88D0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline void Pick()
    {
        
        CallbackList_140EF88D0& tList = *pList;
        unsigned int nListVersion = tList.nVersion;
        unsigned int nCount = tList.nCount;
        if (nVersion != nListVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140EF88D0& tCallback = pList->pElements[i];
                if (tVisited.Find(tCallback).nValue == g_0000000141D38140.nValue)
                {
                    tCurrent = tCallback;
                    nIndex = i;
                    break;
                }
            }
        }
        else if (nIndex < nCount)
            tCurrent = pList->pElements[nIndex];
    }

};

// Steps to the next callback that has not run yet; false when there is none.
// 0x0000000140EF88D0
bool sub_0000000140EF88D0(SetIterator_0000000140EF8030* pIt)
{
    pIt->tCurrent.Clear();
    pIt->Pick();
    if (pIt->tCurrent.IsEmpty())
        return false;
    pIt->tVisited.Add(pIt->tCurrent);
    ++pIt->nIndex;
    return true;
}
