// Assigns a shared pointer to an optional shared reference by copy and swap: a temporary takes the pointer over,
// trades places with this one (0x140BA57F0), and releases the old reference as it goes.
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

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct SharedPtr_140BA60B0
{
    SharedObject* pObject;

    SharedPtr_140BA60B0(SharedPtr_140BA60B0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~SharedPtr_140BA60B0()
    {
        SharedObject* pShared = pObject;
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

// An optional shared pointer: storage for one, and whether it holds one.
struct OptionalShared_140BA57F0
{
    alignas(8) char aStorage[sizeof(SharedPtr_140BA60B0)];
    bool bHas;

    OptionalShared_140BA57F0(SharedPtr_140BA60B0&& tValue)
    {
        bHas = true;
        new (aStorage) SharedPtr_140BA60B0(static_cast<SharedPtr_140BA60B0&&>(tValue));
    }
    ~OptionalShared_140BA57F0()
    {
        if (bHas)
            ((SharedPtr_140BA60B0*)aStorage)->~SharedPtr_140BA60B0();
    }
    OptionalShared_140BA57F0& operator=(SharedPtr_140BA60B0&& tValue);
};

void sub_0000000140BA57F0(OptionalShared_140BA57F0* pLeft, OptionalShared_140BA57F0* pRight);   // 0x0000000140BA57F0

// 0x0000000140BA60B0
OptionalShared_140BA57F0& OptionalShared_140BA57F0::operator=(SharedPtr_140BA60B0&& tValue)
{
    OptionalShared_140BA57F0 tTemp(static_cast<SharedPtr_140BA60B0&&>(tValue));
    sub_0000000140BA57F0(&tTemp, this);
    return *this;
}
