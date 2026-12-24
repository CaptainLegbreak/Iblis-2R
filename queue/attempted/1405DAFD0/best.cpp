extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_1405DAFD0(RefCount_00000001407D5F40* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Object_1405DAFD0;

// A shared pointer; built from a weak one it keeps the count block but drops the object when it has expired.
struct Shared_1405DAFD0
{
    Object_1405DAFD0* pObject;                  // 0x00
    RefCount_00000001407D5F40* pRep;            // 0x08

    Shared_1405DAFD0(Object_1405DAFD0* pFrom, RefCount_00000001407D5F40* pFromRep)
        : pObject(pFrom), pRep(pFromRep)
    {
        if (pRep && !IncrementIfNonZero_1405DAFD0(pRep))
            pObject = 0;
    }
    ~Shared_1405DAFD0()
    {
        RefCount_00000001407D5F40* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

extern Object_1405DAFD0* g_0000000141D39C80;   // 0x0000000141D39C80
extern RefCount_00000001407D5F40* g_0000000141D39C88;   // 0x0000000141D39C88
extern _RTL_SRWLOCK g_0000000141D39C90;   // 0x0000000141D39C90

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct UniqueLock_1405DAFD0
{
    _RTL_SRWLOCK* pLock;                        // 0x00
    bool bOwns;                                 // 0x08
};

struct Pair_1405DAFD0
{
    Shared_1405DAFD0 tShared;                   // 0x00
    UniqueLock_1405DAFD0 tLock;                 // 0x10

    Pair_1405DAFD0(const Shared_1405DAFD0& tFrom, _RTL_SRWLOCK* pHeld)
        : tShared(tFrom.pObject, tFrom.pRep)
    {
        tLock.pLock = pHeld;
        tLock.bOwns = true;
    }
};

// An optional (shared object, held lock) pair.
struct Locked_1405DAFD0
{
    union
    {
        char aStorage[0x20];
        Pair_1405DAFD0 tValue;                  // 0x00
    };
    bool bHasValue;                             // 0x20
};

// Tries the global lock: on success returns the global object (locked from its weak reference) with the held lock,
// otherwise an empty result.
// 0x00000001405DAFD0
Locked_1405DAFD0* sub_00000001405DAFD0(Locked_1405DAFD0* pResult)
{
    _RTL_SRWLOCK* pLock = &g_0000000141D39C90;
    if (TryAcquireSRWLockExclusive(pLock) == 1)
    {
        Object_1405DAFD0* pObject;
        RefCount_00000001407D5F40* pRep;
        {
            Shared_1405DAFD0 tTemp(g_0000000141D39C80, g_0000000141D39C88);
            Shared_1405DAFD0 tCopy(tTemp.pObject, tTemp.pRep);
            pObject = tCopy.pObject;
            pRep = tCopy.pRep;
            tCopy.pRep = 0;
        }
        pResult->tValue.tShared.pObject = pObject;
        pResult->tValue.tShared.pRep = pRep;
        pResult->tValue.tLock.pLock = pLock;
        pResult->tValue.tLock.bOwns = true;
        pResult->bHasValue = true;
    }
    else
    {
        pResult->bHasValue = false;
    }
    return pResult;
}
