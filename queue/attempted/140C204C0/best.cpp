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

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

// An optional intrusive reference to a pooled shared object.
struct OptionalShared_140C204C0
{
    SharedObject* pShared;
    bool bHas;

    void Reset()
    {
        if (bHas)
        {
            SharedObject* pObject = pShared;
            if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
            {
                pObject->Destroy(0);
                sub_00000001407C14D0()->tAllocator.Free(pObject);
            }
        }
        bHas = false;
    }
    void MoveFrom(OptionalShared_140C204C0& tOther)
    {
        pShared = tOther.pShared;
        tOther.pShared = nullptr;
        bHas = true;
    }
};

// Swaps two optional shared references.
// 0x0000000140C204C0
void sub_0000000140C204C0(OptionalShared_140C204C0* pLeft, OptionalShared_140C204C0* pRight)
{
    if (pLeft->bHas && pRight->bHas)
    {
        SharedObject* pShared = pRight->pShared;
        pRight->pShared = pLeft->pShared;
        pLeft->pShared = pShared;
    }
    else if (pLeft->bHas)
    {
        pRight->MoveFrom(*pLeft);
        pLeft->Reset();
    }
    else if (pRight->bHas)
    {
        pLeft->MoveFrom(*pRight);
        pRight->Reset();
    }
}
