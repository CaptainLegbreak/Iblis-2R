// Makes an object that keeps a strong reference to the given handle's object.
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

struct RefCount_141293D00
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
        if (nCount != 0)
        {
            do
            {
                const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    return true;
                nCount = nOld;
            } while (nCount != 0);
        }
        return false;
    }
};

struct Handle_141293D00
{
    void* pObject;                   // 0x00
    RefCount_141293D00* pControl;    // 0x08

    Handle_141293D00(const Handle_141293D00& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (tOther.pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    ~Handle_141293D00()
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

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141709AB8[];   // 0x0000000141709AB8

struct Base_141293D00
{
    const void* pVtbl;               // 0x00
    Handle_141293D00 tHandle;        // 0x08

    Base_141293D00(const Handle_141293D00& tOther) : pVtbl((const char*)g_000000014162B7F8), tHandle(tOther) {}
};

struct Object_141293D00 : Base_141293D00
{
    Object_141293D00(Handle_141293D00 tOther) : Base_141293D00(tOther)
    {
        pVtbl = (const char*)g_0000000141709AB8;
    }
};

// 0x0000000141293D00
Object_141293D00 sub_0000000141293D00(const Handle_141293D00& tHandle)
{
    return Object_141293D00(tHandle);
}
