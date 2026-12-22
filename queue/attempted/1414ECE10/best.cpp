// Under the owner's lock, makes a shared copy of one of its two 0x1E8-byte entries (an index outside 0..1 picks the
// first): allocates and copy-constructs the entry, then a control block (one use, one weak) that owns it.
struct CRITICAL_SECTION_1414ECE10 { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1414ECE10* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1414ECE10* lpCriticalSection);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Entry_1414ECE10
{
    char data[0x1E8];
};
Entry_1414ECE10* sub_00000001414ECF30(void* pMemory, Entry_1414ECE10* pSource);   // 0x00000001414ECF30

extern const char g_00000001417324A8[];   // 0x00000001417324A8

struct ControlBlock_1414ECE10
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Entry_1414ECE10* pObject;               // 0x10
};

struct LockGuard_1414ECE10
{
    CRITICAL_SECTION_1414ECE10* pLock;

    explicit LockGuard_1414ECE10(CRITICAL_SECTION_1414ECE10* pLock_)
        : pLock(pLock_)
    {
        EnterCriticalSection(pLock);
    }

    ~LockGuard_1414ECE10()
    {
        LeaveCriticalSection(pLock);
    }
};

struct SharedEntry_1414ECE10
{
    Entry_1414ECE10* pObject;
    ControlBlock_1414ECE10* pControl;
};

struct Owner_1414ECE10
{
    char pad00[0x28];
    CRITICAL_SECTION_1414ECE10 tLock;       // 0x28
    char pad50[0xE0 - 0x50];
    Entry_1414ECE10* pEntries;              // 0xE0
};

// 0x00000001414ECE10
SharedEntry_1414ECE10* sub_00000001414ECE10(Owner_1414ECE10* pOwner, SharedEntry_1414ECE10* pResult, int nIndex)
{
    long long nSlot = nIndex;
    LockGuard_1414ECE10 tGuard(&pOwner->tLock);
    void* pMemory = GetAllocator()->Allocate(0x1E8, 0x10);
    Entry_1414ECE10* pObject;
    if (pMemory)
    {
        unsigned long long nPick = 0;
        if ((unsigned int)nSlot < 2)
            nPick = nSlot;
        pObject = sub_00000001414ECF30(pMemory, &pOwner->pEntries[nPick]);
    }
    else
        pObject = nullptr;
    pResult->pObject = pObject;
    ControlBlock_1414ECE10* pControl = (ControlBlock_1414ECE10*)GetAllocator()->Allocate(0x18, 0x10);
    if (pControl)
    {
        pControl->nUses = 1;
        pControl->pVtbl = g_00000001417324A8;
        pControl->nWeaks = 1;
        pControl->pObject = pObject;
    }
    pResult->pControl = pControl;
    return pResult;
}
