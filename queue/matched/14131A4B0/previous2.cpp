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

struct RefCount_14131A4B0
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

struct Handle_14131A4B0
{
    void* pObject;                   // 0x00
    RefCount_14131A4B0* pControl;    // 0x08

    Handle_14131A4B0(const Handle_14131A4B0& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (tOther.pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    ~Handle_14131A4B0()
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

extern void* g_0000000141717548[];   // 0x0000000141717548
// iblis: differs this unit's own view of the types; same registers and sizes
extern void* g_00000001417F7000[];   // 0x00000001417F7000
// iblis: differs this unit's own view of the types; same registers and sizes

struct Base_14131A4B0
{
    const void* pVtbl;               // 0x00
    Handle_14131A4B0 tHandle;        // 0x08

    Base_14131A4B0(const Handle_14131A4B0& tOther) : pVtbl((const char*)g_0000000141717548), tHandle(tOther) {}
};

struct Object_14131A4B0 : Base_14131A4B0
{
    Object_14131A4B0(Handle_14131A4B0 tOther) : Base_14131A4B0(tOther)
    {
        pVtbl = (const char*)g_00000001417F7000;
    }
};

// 0x000000014131A4B0
Object_14131A4B0 sub_000000014131A4B0(const Handle_14131A4B0& tHandle)
{
    return Object_14131A4B0(tHandle);
}
