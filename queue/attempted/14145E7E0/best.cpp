// Under the owner's lock, makes a shared copy of one of its two 0x1E8-byte entries (an index outside 0..1 picks the
// first): allocates and copy-constructs the entry, then a control block (one use, one weak) that owns it.
struct CRITICAL_SECTION_14145E7E0 { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14145E7E0* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14145E7E0* lpCriticalSection);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct Entry_14145E7E0
{
    char data[0x1E8];
};
Entry_14145E7E0* sub_000000014145E900(void* pMemory, Entry_14145E7E0* pSource);   // 0x000000014145E900

extern const char g_0000000141645D78[];   // 0x0000000141645D78

struct ControlBlock_14145E7E0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Entry_14145E7E0* pObject;               // 0x10
};

struct LockGuard_14145E7E0
{
    CRITICAL_SECTION_14145E7E0* pLock;

    explicit LockGuard_14145E7E0(CRITICAL_SECTION_14145E7E0* pLock_)
        : pLock(pLock_)
    {
        EnterCriticalSection(pLock);
    }

    ~LockGuard_14145E7E0()
    {
        LeaveCriticalSection(pLock);
    }
};

struct SharedEntry_14145E7E0
{
    Entry_14145E7E0* pObject;
    ControlBlock_14145E7E0* pControl;
};

struct Owner_14145E7E0
{
    char pad00[0x28];
    CRITICAL_SECTION_14145E7E0 tLock;       // 0x28
    char pad50[0xE0 - 0x50];
    Entry_14145E7E0* pEntries;              // 0xE0
};

// 0x000000014145E7E0
SharedEntry_14145E7E0* sub_000000014145E7E0(Owner_14145E7E0* pOwner, SharedEntry_14145E7E0* pResult, int nIndex)
{
    long long nSlot = nIndex;
    LockGuard_14145E7E0 tGuard(&pOwner->tLock);
    void* pMemory = GetAllocator()->Allocate(0x1E8, 0x10);
    Entry_14145E7E0* pObject;
    if (pMemory)
    {
        unsigned long long nPick = 0;
        if ((unsigned int)nSlot < 2)
            nPick = nSlot;
        pObject = sub_000000014145E900(pMemory, &pOwner->pEntries[nPick]);
    }
    else
        pObject = nullptr;
    pResult->pObject = pObject;
    ControlBlock_14145E7E0* pControl = (ControlBlock_14145E7E0*)GetAllocator()->Allocate(0x18, 0x10);
    if (pControl)
    {
        pControl->nUses = 1;
        pControl->pVtbl = g_0000000141645D78;
        pControl->nWeaks = 1;
        pControl->pObject = pObject;
    }
    pResult->pControl = pControl;
    return pResult;
}
