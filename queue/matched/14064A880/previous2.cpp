// Returns a strong reference to the global object together with its lock, which is taken here.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct RefCount_14064A880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    Atomic<long> nUses;    // 0x08
    Atomic<long> nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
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

struct Handle_14064A880
{
    void* pObject;                   // 0x00
    RefCount_14064A880* pControl;    // 0x08

    Handle_14064A880(const Handle_14064A880& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (tOther.pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    ~Handle_14064A880()
    {
        if (pControl)
        {
            if (_InterlockedExchangeAdd(&pControl->nUses, -1) == 1)
            {
                pControl->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pControl->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pControl->DeleteThis();
            }
        }
    }
};

struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct LockedHandle_14064A880
{
    Handle_14064A880 tHandle;        // 0x00
    _RTL_SRWLOCK_STUB* pLock;             // 0x10
    bool bLocked;                    // 0x18

    LockedHandle_14064A880(Handle_14064A880 tOther, _RTL_SRWLOCK_STUB* pNewLock) : tHandle(tOther), pLock(pNewLock), bLocked(true)
    {
        AcquireSRWLockExclusive(pLock);
    }
};

extern Handle_14064A880 g_0000000141E28F00;   // 0x0000000141E28F00
extern _RTL_SRWLOCK_STUB g_0000000141E28F10;       // 0x0000000141E28F10
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x000000014064A880
LockedHandle_14064A880 sub_000000014064A880()
{
    return LockedHandle_14064A880(g_0000000141E28F00, &g_0000000141E28F10);
}
