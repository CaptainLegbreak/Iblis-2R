// 0x0000000140A13670  resets a decoder context: releases its sub-object and frees its buffers through the owner's
// allocator callbacks, clearing each field, and marks the position unknown (-1).

struct Allocator_140A127B0
{
    void* pUser;                                                    // 0x00
    void* (*pfnAlloc)(Allocator_140A127B0* pAllocator, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_140A127B0* pAllocator, void* pMemory);  // 0x10
};

struct Buffers_140A127B0;
void sub_0000000140A127B0(Buffers_140A127B0* pBuffers);   // 0x0000000140A127B0

struct Obj_140A0CE00;
void sub_0000000140A0CE00(Obj_140A0CE00* pThis);   // 0x0000000140A0CE00

struct Owner_140A13670
{
    char aUnk00[0x98];
    Allocator_140A127B0* pAllocator;    // 0x98
};

struct Context_140A13670
{
    Owner_140A13670* pOwner;            // 0x000
    char aUnk008[0x8C];
    int n94;                            // 0x094
    int n98;                            // 0x098
    char aUnk09C[0x04];
    void* pA0;                          // 0x0A0
    unsigned long long nA8;             // 0x0A8
    void* pB0;                          // 0x0B0
    unsigned long long nB8;             // 0x0B8
    char aUnkC0[0x74];
    int n134;                           // 0x134
    void* p138;                         // 0x138
    short n140;                         // 0x140
    char aUnk142[0x06];
    void* p148;                         // 0x148
    char aBuffers150[0x40];             // 0x150
    Obj_140A0CE00* p190;                // 0x190
    long long nPosition;                // 0x198
};

// 0x0000000140A13670
void sub_0000000140A13670(Context_140A13670* pThis)
{
    Allocator_140A127B0* pAllocator = pThis->pOwner->pAllocator;
    if (pThis->p190)
    {
        sub_0000000140A0CE00(pThis->p190);
        pThis->p190 = nullptr;
    }
    if (pThis->p138)
        pAllocator->pfnFree(pAllocator, pThis->p138);
    pThis->p138 = nullptr;
    pThis->n134 = 0;
    if (pThis->p148)
        pAllocator->pfnFree(pAllocator, pThis->p148);
    pThis->p148 = nullptr;
    pThis->n140 = 0;
    sub_0000000140A127B0((Buffers_140A127B0*)pThis->aBuffers150);
    if (pThis->pA0)
        pAllocator->pfnFree(pAllocator, pThis->pA0);
    pThis->pA0 = nullptr;
    if (pThis->pB0)
        pAllocator->pfnFree(pAllocator, pThis->pB0);
    pThis->pB0 = nullptr;
    pThis->n94 = 0;
    pThis->n98 = 0;
    pThis->nA8 = 0;
    pThis->nB8 = 0;
    pThis->nPosition = -1;
}
