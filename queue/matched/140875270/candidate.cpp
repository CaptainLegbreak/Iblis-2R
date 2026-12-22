#include "D2R/Allocator.h"
#include <atomic>

struct Owner_140875270;
struct Value_140875270
{
    char aData[0xAA0];

    Value_140875270(Owner_140875270* pOwner, void* p3, int n4, int n5);   // 0x000000014098AEB0
};

extern void* g_0000000141759998[];   // 0x0000000141759998

struct RefCount_140875270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;    // 0x08
    std::atomic<long> nWeaks;   // 0x0C
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_140875270
{
    void** pVtbl;                           // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union
    {
        Value_140875270 tValue;             // 0x10
    };

    RefCountObj_140875270(Owner_140875270* pOwner);
    ~RefCountObj_140875270() {}
};

struct SharedPtr_140875270
{
    Value_140875270* pValue;                // 0x00
    RefCount_140875270* pRep;               // 0x08

    ~SharedPtr_140875270()
    {
        if (pRep && pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
        {
            pRep->Destroy();
            const long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Owner_140875270
{
    char unk0x00000[0x2DB8];
    void* p2DB8;                            // 0x2DB8
    char unk0x02DC0[0xEEC8 - 0x2DC0];
    int nEEC8;                              // 0xEEC8
    int nEECC;                              // 0xEECC
    char unk0x0EED0[0x25F90 - 0xEED0];
    SharedPtr_140875270 tValue;             // 0x25F90
};

inline RefCountObj_140875270::RefCountObj_140875270(Owner_140875270* pOwner)
{
    nUses = 1;
    nWeaks = 1;
    pVtbl = g_0000000141759998;
    new (&tValue) Value_140875270(pOwner, pOwner->p2DB8, pOwner->nEEC8, pOwner->nEECC);
}

// Makes a new shared value from the owner's settings and drops the old one.
// 0x0000000140875270
void sub_0000000140875270(Owner_140875270* pThis)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140875270), 0x10);
    RefCountObj_140875270* pNew = pMemory ? new (pMemory) RefCountObj_140875270(pThis) : nullptr;
    SharedPtr_140875270 tOld;
    tOld.pRep = pThis->tValue.pRep;
    pThis->tValue.pValue = &pNew->tValue;
    pThis->tValue.pRep = (RefCount_140875270*)pNew;
}
