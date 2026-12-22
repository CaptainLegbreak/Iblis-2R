extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A bound callback: an object and the function to call on it.
struct Callback_140EEC300
{
    void* pObject;                          // 0x00
    void* pfnCall;                          // 0x08

    __forceinline Callback_140EEC300() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140EEC300(const Callback_140EEC300& other) : pObject(nullptr), pfnCall(nullptr) { *this = other; }
    __forceinline Callback_140EEC300& operator=(const Callback_140EEC300& other)
    {
        pfnCall = other.pfnCall;
        pObject = other.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140EEC300& other) const { return pObject == other.pObject && pfnCall == other.pfnCall; }
};
extern const Callback_140EEC300 g_0000000141F96548;   // 0x0000000141F96548
extern const unsigned int g_0000000141D38140;   // 0x0000000141D38140

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_1407F3920
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140EEC300* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * sizeof(Callback_140EEC300) + 7];
    };

    bool SetCapacity(unsigned int nNew);   // 0x00000001407F3920

    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Callback_140EEC300* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140EEC300*)(((unsigned long long)aInline + 7) & ~7ull); }

    __forceinline unsigned int Find(const Callback_140EEC300& tValue)
    {
        unsigned int nFound = g_0000000141D38140;
        unsigned int nCount = Count();
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Callback_140EEC300* pElements = Elements();
            if (pElements[i].pObject == tValue.pObject && pElements[i].pfnCall == tValue.pfnCall)
            {
                nFound = i;
                break;
            }
        }
        return nFound;
    }
    __forceinline bool Reserve(unsigned int nNeeded)
    {
        if (nNeeded <= 16 && !IsHeap())
            return true;
        unsigned int nNew = nNeeded + 8 + nNeeded / 2;
        return nNew >= nNeeded && SetCapacity(nNew);
    }
    __forceinline void Add(const Callback_140EEC300& tValue)
    {
        unsigned int nCount = Count();
        unsigned int nCapacity = 16;
        if (IsHeap())
            nCapacity = tHeap.nCapacity;
        if (nCount < nCapacity || Reserve(nCount + 1))
        {
            nCountAndFlag = (nCountAndFlag & 0x80000000) | (nCount + 1);
            new (&Elements()[nCount]) Callback_140EEC300(tValue);
        }
    }
};

// The list of callbacks: its version changes whenever one is added or removed.
struct CallbackList_140EEC300
{
    Callback_140EEC300* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int unk0x0C;
    unsigned int unk0x10;
    unsigned int nVersion;                  // 0x14
};

// Walks a callback list that may change while its callbacks run: each callback is given once.
struct Iterator_140EEC300
{
    CallbackList_140EEC300* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140EEC300 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    bool Next();
};

// Takes the next callback that was not given yet; false at the end.
// 0x0000000140EEC300
bool Iterator_140EEC300::Next()
{
    tCurrent = Callback_140EEC300();
    unsigned int nListVersion = pList->nVersion;
    unsigned int nCount = pList->nCount;
    _ReadWriteBarrier();
    if (nVersion != nListVersion)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Callback_140EEC300& tCallback = pList->pElements[i];
            if (tVisited.Find(tCallback) == g_0000000141D38140)
            {
                tCurrent = tCallback;
                nIndex = i;
                break;
            }
        }
    }
    else if (nIndex < nCount)
        tCurrent = pList->pElements[nIndex];
    if (tCurrent == g_0000000141F96548)
        return false;
    tVisited.Add(tCurrent);
    ++nIndex;
    return true;
}
