// iblis: std:c++17
// Returns a strong reference to the inner object's shared pointer at +0x1F8/+0x200 (std::weak_ptr::lock shape:
// a use is taken only while the count is non-zero, as std::_Ref_count_base::_Incref_nz does), first making sure
// it exists.
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_00000001414EDA70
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

struct WeakRef_00000001414EDA70
{
    void* pObject;                          // 0x00
    RefCount_00000001414EDA70* pRefCount;   // 0x08
};

struct SharedRef_00000001414EDA70
{
    void* pObject;                          // 0x00
    RefCount_00000001414EDA70* pRefCount;   // 0x08

    // std::shared_ptr's construction from a weak reference (_Construct_from_weak)
    void LockFrom(const WeakRef_00000001414EDA70& tWeak)
    {
        RefCount_00000001414EDA70* pRef = tWeak.pRefCount;
        pObject = tWeak.pObject;
        pRefCount = tWeak.pRefCount;
        if (tWeak.pRefCount)
        {
            if (!tWeak.pRefCount->IncrefNz()) pObject = nullptr;
        }
    }
};

struct Inner_00000001414EDA70
{
    unsigned char pad000[0x1F8];
    WeakRef_00000001414EDA70 tWeak;         // 0x1F8

    SharedRef_00000001414EDA70* sub_00000001414EDA70(SharedRef_00000001414EDA70* pOut) const
    {
        pOut->LockFrom(tWeak);
        return pOut;
    }
};

struct Object_00000001414EDA70
{
    unsigned char pad000[0x18];
    Inner_00000001414EDA70* pInner;         // 0x18

    SharedRef_00000001414EDA70 sub_00000001414EDA70();
};

int sub_00000001414DDBA0();   // 0x00000001414DDBA0

// 0x00000001414EDA70
SharedRef_00000001414EDA70 Object_00000001414EDA70::sub_00000001414EDA70()
{
    if (!pInner->tWeak.pObject && sub_00000001414DDBA0())
        sub_00000001414DDBA0();

    SharedRef_00000001414EDA70 tResult;
    tResult.LockFrom(pInner->tWeak);
    return tResult;
}
