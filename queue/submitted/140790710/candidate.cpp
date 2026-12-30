typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
__forceinline void Free_140790710(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
__forceinline void* Realloc_140790710(void* pMemory, unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
    {
        if (pMemory)
            Free_140790710(pMemory);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, nAlign, 0);
    return sub_0000000140771CE0(pMemory, nSize, nAlign, 0);
}
struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }
extern int g_0000000141C48F60;   // 0x0000000141C48F60
// The position of an array element.
struct Index
{
    int nValue;
};
template <class T>
struct Array_140790710
{
    T* pData;                       // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    __forceinline T& operator[](const Index& t) { return pData[static_cast<unsigned int>(t.nValue)]; }
    __forceinline bool Grow(unsigned int nCount)
    {
        void* const pNew = Realloc_140790710(pData, static_cast<unsigned long long>(nCount) * sizeof(T), 8);
        if (!pNew)
            return false;
        pData = static_cast<T*>(pNew);
        nCapacity = nCount;
        return true;
    }
    // Makes room for one more; false when the storage can't grow.
    __forceinline bool Room(unsigned int nNewSize)
    {
        unsigned int nNewCapacity;
        if (!nNewSize)
            nNewCapacity = 8;
        else
        {
            nNewCapacity = nNewSize + nNewSize / 2 + 8;
            if (nNewCapacity < nNewSize)
                return false;
        }
        return Grow(nNewCapacity);
    }
    __forceinline Index Add(const T& tValue)
    {
        unsigned int o_i = nSize;   // non-original: read through a reference, so that the sum below stays a value of its own
        unsigned int& nIndex = o_i;
        if (nIndex >= nCapacity && !Room(nIndex + 1))
            return (*(Index*)&g_0000000141C48F60);
        nSize = nIndex + 1;
        new (pData + nIndex, Place()) T(tValue);
        return Index{ static_cast<int>(nIndex) };
    }
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
struct Lock_140790710
{
    void* p;                                // 0x00

    __forceinline void Enter() { AcquireSRWLockExclusive(&p); }
    __forceinline void Leave() { ReleaseSRWLockExclusive(&p); }
};
struct Guard_140790710
{
    Lock_140790710* pLock;

    __forceinline Guard_140790710(Lock_140790710& t) : pLock(&t) { pLock->Enter(); }
    __forceinline ~Guard_140790710() { pLock->Leave(); }
};
struct Item_140790710;
struct Listener_140790710
{
    void (*pfn)(void* pContext, Item_140790710* pItem, int nEvent);   // 0x00
    void* pContext;                         // 0x08
};
struct Registry_140790710
{
    char aUnknown00[0x28];
    Item_140790710** ppItems;                       // 0x28
    unsigned int nItems;                    // 0x30
    char aUnknown34[0xC];
    Lock_140790710 tLock;                   // 0x40
    Array_140790710<Listener_140790710> tListeners;         // 0x48

    void AddListener(void (*pfn)(void* pContext, Item_140790710* pItem, int nEvent), void* pContext);
};

// Adds a listener and tells it about every item that is there already.
// 0x0000000140790710
void Registry_140790710::AddListener(void (*pfn)(void* pContext, Item_140790710* pItem, int nEvent), void* pContext)
{
    Listener_140790710 tAdded = { nullptr, nullptr };
    {
        const Guard_140790710 tGuard(tLock);
        const Index tIndex = tListeners.Add(Listener_140790710{ pfn, pContext });
        if (tIndex.nValue != g_0000000141C48F60)
            tAdded = tListeners[tIndex];
    }
    if (tAdded.pfn)
    {
        for (unsigned int i = 0; i < nItems; ++i)
            tAdded.pfn(tAdded.pContext, ppItems[i], 0);
    }
}
