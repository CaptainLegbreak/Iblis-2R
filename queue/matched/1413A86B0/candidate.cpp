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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141802F50[];   // 0x0000000141802F50
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Handle_14131F280
{
    unsigned long long* Restart();   // 0x000000014131F280
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCount_1413A86B0
{
    const void* pVtbl;            // 0x00
    long nUses;                   // 0x08
    long nWeaks;                  // 0x0C

    RefCount_1413A86B0() {}
    RefCount_1413A86B0(const void* pTable)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = pTable;
    }
};

struct WeakPtr_1413A86B0
{
    void* pObject;                // 0x00
    RefCount_1413A86B0* pRep;     // 0x08

    WeakPtr_1413A86B0(const WeakPtr_1413A86B0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct Host_1413A86B0
{
    char pad000[0x148];
    char* pTables;                // 0x148
};

// Watches the host's two tables while it lives.
struct Watcher_1413A86B0
{
    Host_1413A86B0* pHost;        // 0x00
    WeakPtr_1413A86B0 tOwner;     // 0x08
    Watcher_1413A86B0* pSelf;     // 0x18
    bool bDone;                   // 0x20

    Watcher_1413A86B0(Host_1413A86B0* pFrom, const WeakPtr_1413A86B0& tFrom) : pHost(pFrom), tOwner(tFrom), pSelf(this)
    {
        _ReadWriteBarrier();
        bDone = false;
        if (pHost->pTables)
        {
            ((Handle_14131F280*)(pHost->pTables + 0xC0))->Restart();
            ((Handle_14131F280*)(pHost->pTables + 0xD0))->Restart();
        }
    }
};

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413A86B0 : RefCount_1413A86B0
{
    Watcher_1413A86B0 tObject;    // 0x10

    RefCountObj_1413A86B0(Host_1413A86B0* pHost, const WeakPtr_1413A86B0& tOwner)
        : RefCount_1413A86B0(g_0000000141802F50), tObject(pHost, tOwner)
    {
    }
};

struct SharedPtr_1413A86B0
{
    Watcher_1413A86B0* pObject;
    RefCountObj_1413A86B0* pRep;
};

// make_shared<Watcher>(pHost, tOwner).
// 0x00000001413A86B0
SharedPtr_1413A86B0 sub_00000001413A86B0(Host_1413A86B0* pHost, const WeakPtr_1413A86B0& tOwner)
{
    void* pMemory = GetAllocator()->Alloc(0x38, 0x10);
    RefCountObj_1413A86B0* pRep = new (pMemory) RefCountObj_1413A86B0(pHost, tOwner);
    SharedPtr_1413A86B0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
