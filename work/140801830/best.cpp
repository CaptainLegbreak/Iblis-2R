inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
// 0x0000000140801830  Dispatcher_140801830::AddListener

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
extern int g_0000000141D38140;   // 0x0000000141D38140

__forceinline void* Reallocate_140801830(void* pMemory, unsigned long long nSize)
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
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

typedef void (*Callback_140801830)(void* pContext, void* pArg, int nArg);

struct Listener_140801830
{
    Callback_140801830 pfnCallback;         // 0x00
    void* pContext;                         // 0x08
};

template<class Item> struct Values_140801830
{
    Item* pValues;                          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nWanted)
    {
        void* pNew = Reallocate_140801830(pValues, (unsigned long long)nWanted * sizeof(Item));
        if (pNew)
        {
            pValues = (Item*)pNew;
            nCapacity = nWanted;
        }
        return pNew != nullptr;
    }
    __forceinline bool Grow(unsigned int nNewSize)
    {
        unsigned int nGrow;
        if (!nNewSize)
            nGrow = nNewSize + 8;
        else
        {
            nGrow = nNewSize + 8 + (nNewSize >> 1);
            if (nGrow < nNewSize)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline bool Add(Item&& t)
    {
        const unsigned int nOld = nCount;
        int nOk = 1;
        if (nOld >= nCapacity)
            nOk = Grow(nOld + 1);
        if (nOk)
            goto Store;
        return false;
    Store:
        {
            ++nCount;
            Item* pSlot = &pValues[nOld];
            if (pSlot)
                new (pSlot) Item(static_cast<Item&&>(t));
        }
        return true;
    }
};

struct Dispatcher_140801830
{
    char pad00[0x28];
    void** ppArgs;                          // 0x28
    unsigned int nArgs;                     // 0x30
    char pad34[0x0C];
    _RTL_SRWLOCK tLock;                     // 0x40
    Values_140801830<Listener_140801830> tListeners; // 0x48
    void AddListener(Callback_140801830 pfnCallback, void* pContext);
};

// 0x0000000140801830
void Dispatcher_140801830::AddListener(Callback_140801830 pfnCallback, void* pContext)
{
    AcquireSRWLockExclusive(&tLock);
    Listener_140801830 tListener = { pfnCallback, pContext };
    Callback_140801830 pfnAdded = nullptr;
    void* pContextAdded = nullptr;
    const unsigned int nOld = tListeners.nCount;
    if (tListeners.Add(static_cast<Listener_140801830&&>(tListener)))
    {
        if (nOld != (unsigned int)g_0000000141D38140)
        {
            Listener_140801830 tAdded = tListeners.pValues[nOld];
            pfnAdded = tAdded.pfnCallback;
            pContextAdded = tAdded.pContext;
        }
    }
    ReleaseSRWLockExclusive(&tLock);
    if (pfnAdded && nArgs)
    {
        for (unsigned int i = 0; i < nArgs; ++i)
            pfnAdded(pContextAdded, ppArgs[i], 0);
    }
}
