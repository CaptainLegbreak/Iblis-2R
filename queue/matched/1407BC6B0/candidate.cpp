extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct RefCount_1407BC6B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A strong reference: the object and its count block.
struct Ref_1407BC6B0
{
    void* pObject;                          // 0x00
    RefCount_1407BC6B0* pRep;               // 0x08

    ~Ref_1407BC6B0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1407BC6B0* p = pRep;
            p->Destroy();
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

// A weak reference, locked into a strong one (the object is null once it has expired).
struct WeakRef_1407BC6B0
{
    void* pObject;                          // 0x00
    RefCount_1407BC6B0* pRep;               // 0x08
};

struct Locked_1407BC6B0
{
    void* pObject;
    RefCount_1407BC6B0* pRep;

    ~Locked_1407BC6B0()
    {
        RefCount_1407BC6B0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Store_1407BC6B0
{
    char tLock[0x28];                       // 0x00 (CRITICAL_SECTION)
    char tMap[0x10];                        // 0x28
};
struct Registry_1407BC6B0
{
    char pad00[0x48];
    Store_1407BC6B0 tStore;                 // 0x48
};

void sub_00000001407BB660(void* pMap, const int* pKey, Ref_1407BC6B0* pValue);   // 0x00000001407BB660



// The callable's captures: the registry, the key and a weak reference to the value.
struct Arg_1407BC6B0
{
    int nKey;
    int nPad;
};

struct Callable_1407BC6B0
{
    const void* pVTable;
    Registry_1407BC6B0* pRegistry;          // 0x08
    int nKey;                               // 0x10
    WeakRef_1407BC6B0 tValue;               // 0x18
};

// Locks the captured value and stores it under the key in the registry's map, inside its lock.
// 0x00000001407BC6B0
bool sub_00000001407BC6B0(Callable_1407BC6B0* pThis, Arg_1407BC6B0 tArg)
{
    Locked_1407BC6B0 tLocked;
    tLocked.pRep = pThis->tValue.pRep;
    Registry_1407BC6B0* pRegistry = pThis->pRegistry;
    int nThisKey = pThis->nKey;
    tLocked.pObject = pThis->tValue.pObject;
    if (tLocked.pRep && !tLocked.pRep->IncrefNz())
        tLocked.pObject = nullptr;
    Store_1407BC6B0* pStore = &pRegistry->tStore;
    Ref_1407BC6B0 tRef;
    tRef.pObject = tLocked.pObject;
    tRef.pRep = tLocked.pRep;
    if (tRef.pRep && !tRef.pRep->IncrefNz())
        tRef.pObject = nullptr;
    tArg.nKey = nThisKey;
    EnterCriticalSection(pStore->tLock);
    sub_00000001407BB660(pStore->tMap, &tArg.nKey, &tRef);
    LeaveCriticalSection(pStore->tLock);
    return true;
}
