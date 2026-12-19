extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_14064A980(RefCount_0000000140847080* pRep)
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

struct Object_14064A980;

// A shared pointer; built from a weak one it keeps the count block but drops the object when it has expired.
struct Shared_14064A980
{
    Object_14064A980* pObject;                  // 0x00
    RefCount_0000000140847080* pRep;            // 0x08

    Shared_14064A980(Object_14064A980* pFrom, RefCount_0000000140847080* pFromRep)
        : pObject(pFrom), pRep(pFromRep)
    {
        if (pRep && !IncrementIfNonZero_14064A980(pRep))
            pObject = 0;
    }
    ~Shared_14064A980()
    {
        RefCount_0000000140847080* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

extern Object_14064A980* g_0000000141E28F00;   // 0x0000000141E28F00
extern RefCount_0000000140847080* g_0000000141E28F08;   // 0x0000000141E28F08
extern _RTL_SRWLOCK g_0000000141E28F10;   // 0x0000000141E28F10

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct UniqueLock_14064A980
{
    _RTL_SRWLOCK* pLock;                        // 0x00
    bool bOwns;                                 // 0x08
};

struct Pair_14064A980
{
    Shared_14064A980 tShared;                   // 0x00
    UniqueLock_14064A980 tLock;                 // 0x10

    Pair_14064A980(const Shared_14064A980& tFrom, _RTL_SRWLOCK* pHeld)
        : tShared(tFrom.pObject, tFrom.pRep)
    {
        tLock.pLock = pHeld;
        tLock.bOwns = true;
    }
};

// An optional (shared object, held lock) pair.
struct Locked_14064A980
{
    union
    {
        char aStorage[0x20];
        Pair_14064A980 tValue;                  // 0x00
    };
    bool bHasValue;                             // 0x20
};

// Tries the global lock: on success returns the global object (locked from its weak reference) with the held lock,
// otherwise an empty result.
// 0x000000014064A980
Locked_14064A980* sub_000000014064A980(Locked_14064A980* pResult)
{
    _RTL_SRWLOCK* pLock = &g_0000000141E28F10;
    if (TryAcquireSRWLockExclusive(pLock) == 1)
    {
        Object_14064A980* pObject;
        RefCount_0000000140847080* pRep;
        {
            Shared_14064A980 tTemp(g_0000000141E28F00, g_0000000141E28F08);
            Shared_14064A980 tCopy(tTemp.pObject, tTemp.pRep);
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
