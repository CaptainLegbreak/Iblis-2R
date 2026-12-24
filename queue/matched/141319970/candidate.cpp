extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141715ED0[];   // 0x0000000141715ED0
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Handle_141298CD0
{
    unsigned long long* Restart();   // 0x0000000141298CD0
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCount_141319970
{
    const void* pVtbl;            // 0x00
    long nUses;                   // 0x08
    long nWeaks;                  // 0x0C

    RefCount_141319970() {}
    RefCount_141319970(const void* pTable)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = pTable;
    }
};

struct WeakPtr_141319970
{
    void* pObject;                // 0x00
    RefCount_141319970* pRep;     // 0x08

    WeakPtr_141319970(const WeakPtr_141319970& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct Host_141319970
{
    char pad000[0x148];
    char* pTables;                // 0x148
};

// Watches the host's two tables while it lives.
struct Watcher_141319970
{
    Host_141319970* pHost;        // 0x00
    WeakPtr_141319970 tOwner;     // 0x08
    Watcher_141319970* pSelf;     // 0x18
    bool bDone;                   // 0x20

    Watcher_141319970(Host_141319970* pFrom, const WeakPtr_141319970& tFrom) : pHost(pFrom), tOwner(tFrom), pSelf(this)
    {
        _ReadWriteBarrier();
        bDone = false;
        if (pHost->pTables)
        {
            ((Handle_141298CD0*)(pHost->pTables + 0xC0))->Restart();
            ((Handle_141298CD0*)(pHost->pTables + 0xD0))->Restart();
        }
    }
};

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141319970 : RefCount_141319970
{
    Watcher_141319970 tObject;    // 0x10

    RefCountObj_141319970(Host_141319970* pHost, const WeakPtr_141319970& tOwner)
        : RefCount_141319970(g_0000000141715ED0), tObject(pHost, tOwner)
    {
    }
};

struct SharedPtr_141319970
{
    Watcher_141319970* pObject;
    RefCountObj_141319970* pRep;
};

// make_shared<Watcher>(pHost, tOwner).
// 0x0000000141319970
SharedPtr_141319970 sub_0000000141319970(Host_141319970* pHost, const WeakPtr_141319970& tOwner)
{
    void* pMemory = GetAllocator()->Alloc(0x38, 0x10);
    RefCountObj_141319970* pRep = new (pMemory) RefCountObj_141319970(pHost, tOwner);
    SharedPtr_141319970 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
