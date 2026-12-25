// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd, _InterlockedDecrement)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_140755A00
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();    // +0x10
    virtual void DeleteThis(); // +0x18
    long volatile nUses;       // 0x08
    long volatile nWeaks;      // 0x0C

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

struct WeakRef_140755A00
{
    void* pObject;                 // 0x00
    RefCount_140755A00* pRefCount; // 0x08
};

struct SharedRef_140755A00
{
    void* pObject;                 // 0x00
    RefCount_140755A00* pRefCount; // 0x08

    // std::shared_ptr's construction from a weak reference (_Construct_from_weak)
    void LockFrom(const WeakRef_140755A00& tWeak)
    {
        pObject = tWeak.pObject;
        pRefCount = tWeak.pRefCount;
        if (tWeak.pRefCount)
        {
            if (!tWeak.pRefCount->IncrefNz())
                pObject = nullptr;
        }
    }
};

// A strong reference with the value that goes with it.
struct Lease_140755A00
{
    void* pOwner;             // 0x00
    SharedRef_140755A00 tRef; // 0x08
    void* pValue;             // 0x18

    ~Lease_140755A00()
    {
        if (tRef.pRefCount && ((*(std::atomic<int>*)(&tRef.pRefCount->nUses)).fetch_sub(1) - 1) == 0)
        {
            RefCount_140755A00* pRefCount = tRef.pRefCount;
            pRefCount->Destroy();
            long nOld = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nOld - 1 == 0)
                tRef.pRefCount->DeleteThis();
        }
    }
};

bool sub_0000000140753F30(Lease_140755A00* pLease); // 0x0000000140753F30

struct Holder_140755A00
{
    void* pVtbl;             // 0x00
    void* pOwner;            // 0x08
    WeakRef_140755A00 tWeak; // 0x10
    void* pValue;            // 0x20
};

// Locks the holder's weak reference and passes it, with the holder's owner and value, to 0x140753F30.
static __forceinline bool PassLocked(Holder_140755A00* pHolder) {
    Lease_140755A00 tLease;
    tLease.pOwner = pHolder->pOwner;
    tLease.tRef.LockFrom(pHolder->tWeak);
    tLease.pValue = pHolder->pValue;
    return sub_0000000140753F30(&tLease);
}
// 0x0000000140755A00
bool sub_0000000140755A00(Holder_140755A00* pHolder)
{ return PassLocked(pHolder); }
