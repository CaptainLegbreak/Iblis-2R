// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd, _InterlockedDecrement)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_1407C6360
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();                 // +0x10
    virtual void DeleteThis();              // +0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // std::_Ref_count_base::_Decref and _Decwref
    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }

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


struct WeakRef_1407C6360
{
    void* pObject;                          // 0x00
    RefCount_1407C6360* pRefCount;   // 0x08
};

struct SharedRef_1407C6360
{
    void* pObject;                          // 0x00
    RefCount_1407C6360* pRefCount;   // 0x08

    // std::shared_ptr's construction from a weak reference (_Construct_from_weak)
    void LockFrom(const WeakRef_1407C6360& tWeak)
    {
        RefCount_1407C6360* pRef = tWeak.pRefCount;
        pObject = tWeak.pObject;
        pRefCount = tWeak.pRefCount;
        if (tWeak.pRefCount)
        {
            if (!tWeak.pRefCount->IncrefNz()) pObject = nullptr;
        }
    }
};


// A strong reference with the value that goes with it.
struct Lease_1407C6360
{
    SharedRef_1407C6360 tRef;               // 0x00
    void* pValue;                           // 0x10

    ~Lease_1407C6360()
    {
        if (tRef.pRefCount && _InterlockedDecrement(&tRef.pRefCount->nUses) == 0)
        {
            RefCount_1407C6360* pRefCount = tRef.pRefCount;
            pRefCount->Destroy();
            long nOld = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nOld - 1 == 0)
                tRef.pRefCount->DeleteThis();
        }
    }
};

bool sub_00000001407C4E00(Lease_1407C6360* pLease);   // 0x00000001407C4E00

struct Holder_1407C6360
{
    void* pVtbl;                            // 0x00
    WeakRef_1407C6360 tWeak;                // 0x08
    void* pValue;                           // 0x18
};

// Locks the holder's weak reference and passes it, with the holder's value, to 0x1407C4E00.
// 0x00000001407C6360
bool sub_00000001407C6360(Holder_1407C6360* pHolder)
{
    Lease_1407C6360 tLease;
    tLease.tRef.LockFrom(pHolder->tWeak);
    tLease.pValue = pHolder->pValue;
    return sub_00000001407C4E00(&tLease);
}
