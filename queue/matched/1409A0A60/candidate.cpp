// 0x00000001409A0A60  resets a decoder context: releases its sub-object and frees its buffers through the owner's
// allocator callbacks, clearing each field, and marks the position unknown (-1).

struct Allocator_14099FBA0
{
    void* pUser;                                                    // 0x00
    void* (*pfnAlloc)(Allocator_14099FBA0* pAllocator, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_14099FBA0* pAllocator, void* pMemory);  // 0x10
};

struct Buffers_14099FBA0;
void sub_000000014099FBA0(Buffers_14099FBA0* pBuffers);   // 0x000000014099FBA0

struct Obj_14099A1F0;
void sub_000000014099A1F0(Obj_14099A1F0* pThis);   // 0x000000014099A1F0

struct Owner_1409A0A60
{
    char aUnk00[0x98];
    Allocator_14099FBA0* pAllocator;    // 0x98
};

struct Context_1409A0A60
{
    Owner_1409A0A60* pOwner;            // 0x000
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
    Obj_14099A1F0* p190;                // 0x190
    long long nPosition;                // 0x198
};

// 0x00000001409A0A60
void sub_00000001409A0A60(Context_1409A0A60* pThis)
{
    Allocator_14099FBA0* pAllocator = pThis->pOwner->pAllocator;
    if (pThis->p190)
    {
        sub_000000014099A1F0(pThis->p190);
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
    sub_000000014099FBA0((Buffers_14099FBA0*)pThis->aBuffers150);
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
