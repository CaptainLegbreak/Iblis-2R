// iblis: std:c++17
// Returns a strong reference to the inner object's shared pointer at +0x218/+0x220 (std::weak_ptr::lock shape:
// a use is taken only while the count is non-zero, as std::_Ref_count_base::_Incref_nz does), first making sure
// it exists.
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_000000014145F4C0
{
    void* pVtbl;                            // 0x00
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
};


struct WeakRef_000000014145F4C0
{
    void* pObject;                          // 0x00
    RefCount_000000014145F4C0* pRefCount;   // 0x08
};

struct SharedRef_000000014145F4C0
{
    void* pObject;                          // 0x00
    RefCount_000000014145F4C0* pRefCount;   // 0x08

    // std::shared_ptr's construction from a weak reference (_Construct_from_weak)
    void LockFrom(const WeakRef_000000014145F4C0& tWeak)
    {
        pObject = tWeak.pObject;
        pRefCount = tWeak.pRefCount;
        if (tWeak.pRefCount && !tWeak.pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Inner_000000014145F4C0
{
    unsigned char pad000[0x218];
    WeakRef_000000014145F4C0 tWeak;         // 0x218

    SharedRef_000000014145F4C0* GetRef(SharedRef_000000014145F4C0* pOut) const
    {
        pOut->LockFrom(tWeak);
        return pOut;
    }
};

struct Object_000000014145F4C0
{
    unsigned char pad000[0x18];
    Inner_000000014145F4C0* pInner;         // 0x18

    SharedRef_000000014145F4C0 GetRef();
};

int sub_000000014144F570();   // 0x000000014144F570

// 0x000000014145F4C0
SharedRef_000000014145F4C0 Object_000000014145F4C0::GetRef()
{
    if (!pInner->tWeak.pObject && sub_000000014144F570())
        sub_000000014144F570();

    SharedRef_000000014145F4C0 tResult;
    tResult.LockFrom(pInner->tWeak);
    return tResult;
}
