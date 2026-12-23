// Assigns a shared pointer to an optional shared reference by copy and swap: a temporary takes the pointer over,
// trades places with this one (0x140C204C0), and releases the old reference as it goes.
#include <intrin.h>
#include <new>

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

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct SharedPtr_140C20D80
{
    SharedObject* pObject;

    SharedPtr_140C20D80(SharedPtr_140C20D80&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~SharedPtr_140C20D80()
    {
        SharedObject* pShared = pObject;
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

// An optional shared pointer: storage for one, and whether it holds one.
struct OptionalShared_140C204C0
{
    alignas(8) char aStorage[sizeof(SharedPtr_140C20D80)];
    bool bHas;

    OptionalShared_140C204C0(SharedPtr_140C20D80&& tValue)
    {
        bHas = true;
        new (aStorage) SharedPtr_140C20D80(static_cast<SharedPtr_140C20D80&&>(tValue));
    }
    ~OptionalShared_140C204C0()
    {
        if (bHas)
            ((SharedPtr_140C20D80*)aStorage)->~SharedPtr_140C20D80();
    }
    OptionalShared_140C204C0& operator=(SharedPtr_140C20D80&& tValue);
};

void sub_0000000140C204C0(OptionalShared_140C204C0* pLeft, OptionalShared_140C204C0* pRight);   // 0x0000000140C204C0

// 0x0000000140C20D80
OptionalShared_140C204C0& OptionalShared_140C204C0::operator=(SharedPtr_140C20D80&& tValue)
{
    OptionalShared_140C204C0 tTemp(static_cast<SharedPtr_140C20D80&&>(tValue));
    sub_0000000140C204C0(&tTemp, this);
    return *this;
}
