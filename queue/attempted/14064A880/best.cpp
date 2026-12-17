// A getter that locks a global weak reference and returns it together with a held exclusive lock on a global SRW lock.
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);

struct RefCount_14064A880
{
    virtual void Unused0();
    virtual void Unused1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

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
    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

extern void* g_0000000141E28F00;                        // 0x0000000141E28F00
extern RefCount_14064A880* g_0000000141E28F08;          // 0x0000000141E28F08
extern _RTL_SRWLOCK_STUB g_0000000141E53888;            // 0x0000000141E28F10

struct Locked_14064A880
{
    void* pObject;                          // 0x00
    RefCount_14064A880* pRep;               // 0x08
    _RTL_SRWLOCK_STUB* pLock;               // 0x10
    bool bOwns;                             // 0x18
};

// 0x000000014064A880
Locked_14064A880* sub_000000014064A880(Locked_14064A880* pOut)
{
    RefCount_14064A880* pRep = g_0000000141E28F08;
    void* pObject = g_0000000141E28F00;
    if (!pRep)
    {
        pOut->pObject = pObject;
        pOut->pRep = pRep;
    }
    else if (pRep->IncrefNz())
    {
        pOut->pObject = pObject;
        pOut->pRep = pRep;
    }
    else
    {
        pOut->pObject = nullptr;
        pOut->pRep = pRep;
    }
    if (pOut->pRep && !pOut->pRep->IncrefNz())
        pOut->pObject = nullptr;
    pOut->pLock = &g_0000000141E53888;
    pOut->bOwns = true;
    AcquireSRWLockExclusive(&g_0000000141E53888);
    if (pRep)
        pRep->Decref();
    return pOut;
}
