#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1412C3750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;  // 0x08
    volatile long nWeaks; // 0x0C
};

struct Node_1412C3750
{
    char pad00[0x18];
    RefCount_1412C3750* pRep; // 0x18
};

struct Owner_1412C3750
{
    char pad00[0x30];
    char tAllocator[8]; // 0x30
};

struct Head_140B915F0;
struct Node_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pAllocator, Node_140B915F0* pNode);   // 0x0000000140B915F0

// Drops the node's shared reference, then hands the node back to the allocator at +0x30.
// 0x00000001412C3750
void sub_00000001412C3750(Owner_1412C3750* pThis, Node_1412C3750* pNode)
{
    RefCount_1412C3750* pRep = pNode->pRep;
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
    { auto t_1068 = pThis->tAllocator; sub_0000000140B915F0((Head_140B915F0*)t_1068, (Node_140B915F0*)pNode); }
}
