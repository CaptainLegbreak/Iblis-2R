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

struct RefCount_1405DAED0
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

struct Handle_1405DAED0
{
    void* pObject;                   // 0x00
    RefCount_1405DAED0* pControl;    // 0x08

    Handle_1405DAED0(const Handle_1405DAED0& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (tOther.pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    ~Handle_1405DAED0()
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

struct LockedHandle_1405DAED0
{
    Handle_1405DAED0 tHandle;        // 0x00
    _RTL_SRWLOCK_STUB* pLock;             // 0x10
    bool bLocked;                    // 0x18

    LockedHandle_1405DAED0(Handle_1405DAED0 tOther, _RTL_SRWLOCK_STUB* pNewLock) : tHandle(tOther), pLock(pNewLock), bLocked(true)
    {
        AcquireSRWLockExclusive(pLock);
    }
};

extern Handle_1405DAED0 g_0000000141D39C80;   // 0x0000000141D39C80
extern _RTL_SRWLOCK_STUB g_0000000141D39C90;       // 0x0000000141D39C90

// 0x00000001405DAED0
LockedHandle_1405DAED0 sub_00000001405DAED0()
{
    return LockedHandle_1405DAED0(g_0000000141D39C80, &g_0000000141D39C90);
}
