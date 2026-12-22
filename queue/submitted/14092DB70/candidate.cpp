struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_140951010;
void sub_0000000140951010(Object_140951010* pObject);   // 0x0000000140951010

// Objects waiting to be deleted, behind a lock.
struct Graveyard_14092DB70
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Object_140951010** ppObjects;           // 0x08
    unsigned long long nCount;              // 0x10
};

struct Owner_14092DB70
{
    char pad00000[0x32240];
    Graveyard_14092DB70 tGraveyard;         // 0x32240
};

// Deletes every object waiting in the owner's list (destructor 0x140951010, then the allocator), under its lock,
// and empties the list.
// 0x000000014092DB70
void sub_000000014092DB70(Owner_14092DB70* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tGraveyard.tLock);
    Object_140951010** ppEnd = pOwner->tGraveyard.ppObjects + pOwner->tGraveyard.nCount;
    for (Object_140951010** pp = pOwner->tGraveyard.ppObjects; pp != ppEnd; ++pp)
    {
        Object_140951010* pObject = *pp;
        if (pObject)
        {
            sub_0000000140951010(pObject);
            GetAllocator()->Free(pObject);
        }
    }
    pOwner->tGraveyard.nCount = 0;
    ReleaseSRWLockExclusive(&pOwner->tGraveyard.tLock);
}
