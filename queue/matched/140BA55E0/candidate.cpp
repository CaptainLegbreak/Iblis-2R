#include <intrin.h>

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Result_140BA55E0
{
    void* a[3];

    Result_140BA55E0(const Result_140BA55E0& tOther);
};

// An optional counted reference to a shared object.
struct OptionalShared_140BA55E0
{
    alignas(8) unsigned char aStorage[8];   // 0x00: the shared object pointer when bHasValue
    bool bHasValue;                 // 0x08

    SharedObject*& Shared() { return *reinterpret_cast<SharedObject**>(aStorage); }
    SharedObject* const& Shared() const { return *reinterpret_cast<SharedObject* const*>(aStorage); }

    OptionalShared_140BA55E0(const OptionalShared_140BA55E0& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
        {
            Shared() = tOther.Shared();
            if (Shared())
                _InterlockedExchangeAdd16(&Shared()->nRefs, 1);
        }
    }
    ~OptionalShared_140BA55E0()
    {
        if (bHasValue)
        {
            SharedObject* pObject = Shared();
            if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
            {
                pObject->Destroy(0);
                sub_0000000140750C80()->tAllocator.Free(pObject);
            }
        }
    }

    Result_140BA55E0 Resolve() const;   // 0x0000000140BA57F0
};

// Resolves a copy of the optional reference.
// 0x0000000140BA55E0
Result_140BA55E0 sub_0000000140BA55E0(const OptionalShared_140BA55E0& tSource)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Result_140BA55E0
    {
        OptionalShared_140BA55E0 tCopy(tSource);
        return tCopy.Resolve();
    }();
}
