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

// An optional intrusive reference to a pooled shared object.
struct OptionalShared_140BA57F0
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
                sub_0000000140750C80()->tAllocator.Free(pObject);
            }
        }
        bHas = false;
    }
    void MoveFrom(OptionalShared_140BA57F0& tOther)
    {
        pShared = tOther.pShared;
        tOther.pShared = nullptr;
        bHas = true;
    }
};

// Swaps two optional shared references.
// 0x0000000140BA57F0
void sub_0000000140BA57F0(OptionalShared_140BA57F0* pLeft, OptionalShared_140BA57F0* pRight)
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
