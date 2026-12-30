// iblis: std:c++17
#include <iso646.h>
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60


struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};


extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
__forceinline long Drop(volatile long* const pn) { return _InterlockedExchangeAdd(pn, -1); }
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline bool DropUse() { return _InterlockedExchangeAdd(&nUses, -1) == 1; }
    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddRef()
    {
        long n = nUses;
        while (n)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = Drop(&nWeaks);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
template <class T>
__forceinline void Exchange(T& a, T& b)
{
    T const t = a;
    a = b;
    b = t;
}
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
struct Lock_141472C90
{
    _RTL_SRWLOCK_STUB* p;
    __forceinline explicit Lock_141472C90(_RTL_SRWLOCK_STUB& r) { AcquireSRWLockExclusive(&r); p = &r; }
    __forceinline ~Lock_141472C90() { ReleaseSRWLockExclusive(p); }
};
struct Limiter_141480FF0;
// The limiter as the map keeps it.
struct Shared_141473450
{
    Limiter_141480FF0* pObject;                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline ~Shared_141473450()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
__forceinline long DropUse(IRefCount* p) { return _InterlockedExchangeAdd(&p->nUses, -1); }
// The limiter as it is made: the count is read again after each call.
struct Shared_141480FF0
{
    Limiter_141480FF0* pObject;                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline bool HasLast() const { return pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1; }
    Shared_141480FF0(const Shared_141480FF0& t);
    __forceinline ~Shared_141480FF0()
    {
        if (pRep && Drop(&pRep->nUses) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            long nLeft = Drop(&p->nWeaks);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
__forceinline void Assign_141472C90(Shared_141473450& tTo, Limiter_141480FF0* p, const IRefCount* const& pIn)
{
    if (const_cast<IRefCount*>(pIn) && !const_cast<IRefCount*>(pIn)->TryAddRef())
        p = nullptr;
    IRefCount* const pNew = const_cast<IRefCount*>(pIn);
    tTo.pObject = p;
    for (int i = 0; i < 1; ++i)
    {
        IRefCount* const& rOld = tTo.pRep;
        IRefCount* const pOld = rOld;
        tTo.pRep = pNew;
        if (pOld)
            pOld->Release();
    }
}
struct RuleKey_141480AB0;
struct Rule_141480C00
{
    float fRate;                                // 0x00
    int nBurst;                                 // 0x04
};
String_1400357E0 sub_0000000141480AB0(const RuleKey_141480AB0& tKey);   // 0x0000000141480AB0
String_1400357E0 sub_0000000141480C00(const Rule_141480C00& tRule);   // 0x0000000141480C00
Shared_141480FF0 sub_0000000141480FF0(int nBurst, float fRate, int nSeconds);   // 0x0000000141480FF0
struct Map_141473450
{
    Shared_141473450& sub_0000000141473450(const RuleKey_141480AB0& tKey);   // 0x0000000141473450
};
struct Limits_141472C90
{
    char a00[0x58];
    int nSeconds;                               // 0x58
    int n5C;                                    // 0x5c
    Map_141473450 tRules;                       // 0x60
    char a61[0x27];
    _RTL_SRWLOCK_STUB tLock;                    // 0x88

    bool sub_0000000141472C90(const RuleKey_141480AB0& tKey, const Rule_141480C00& tRule);
};

// Adds a rule, or puts it in place of the one that has its key; says whether the rule could be made.
// 0x0000000141472C90
bool Limits_141472C90::sub_0000000141472C90(const RuleKey_141480AB0& tKey, const Rule_141480C00& tRule)
{
    const Shared_141480FF0 tLimiter(sub_0000000141480FF0(tRule.nBurst, tRule.fRate, nSeconds));
    if (Limiter_141480FF0* const p = tLimiter.pObject)
    {
        Lock_141472C90 tGuard(tLock);
        Assign_141472C90(tRules.sub_0000000141473450(tKey), p, tLimiter.pRep);
        return true;
    }
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "Failed to add rule: %s, %s", sub_0000000141480AB0(tKey).pData, sub_0000000141480C00(tRule).pData);
    return false;
}
