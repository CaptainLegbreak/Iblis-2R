extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14134A530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Node_14134A530
{
    char pad00[0x18];
    RefCount_14134A530* pRep;       // 0x18
};

struct Owner_14134A530
{
    char pad00[0x30];
    char tAllocator[8];             // 0x30
};

void sub_0000000140C0C2C0(void* pAllocator, Node_14134A530* pNode);   // 0x0000000140C0C2C0

// Drops the node's shared reference, then hands the node back to the allocator at +0x30.
// 0x000000014134A530
void sub_000000014134A530(Owner_14134A530* pThis, Node_14134A530* pNode)
{
    RefCount_14134A530* pRep = pNode->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
    sub_0000000140C0C2C0(pThis->tAllocator, pNode);
}
