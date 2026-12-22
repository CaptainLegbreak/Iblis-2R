#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14134A530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;  // 0x08
    volatile long nWeaks; // 0x0C
};

struct Node_14134A530
{
    char pad00[0x18];
    RefCount_14134A530* pRep; // 0x18
};

struct Owner_14134A530
{
    char pad00[0x30];
    char tAllocator[8]; // 0x30
};

struct Head_140C0C2C0;
struct Node_140C0C2C0;
void sub_0000000140C0C2C0(Head_140C0C2C0* pAllocator, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

// Drops the node's shared reference, then hands the node back to the allocator at +0x30.
// 0x000000014134A530
void sub_000000014134A530(Owner_14134A530* pThis, Node_14134A530* pNode)
{
    RefCount_14134A530* pRep = pNode->pRep;
    if (pRep)
    {
        if ((*(std::atomic<int>*)(&pRep->nUses)).fetch_sub(1) - 1 == 0)
        {
            pRep->Destroy();
            struct { long v; } nWeaksHeld;   // non-original: a one-member struct decides the register
    nWeaksHeld.v = _InterlockedExchangeAdd(&pRep->nWeaks, -1); long nWeaks = nWeaksHeld.v;
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
    { auto t_1068 = pThis->tAllocator; sub_0000000140C0C2C0((Head_140C0C2C0*)t_1068, (Node_140C0C2C0*)pNode); }
}
