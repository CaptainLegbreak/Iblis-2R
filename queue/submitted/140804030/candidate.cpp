#include "D2R/Allocator.h"
#include <atomic>

struct Owner_140804030;
struct Value_140804030
{
    char aData[0xAA0];

    Value_140804030(Owner_140804030* pOwner, void* p3, int n4, int n5);   // 0x0000000140918310
};

extern void* g_000000014166C7F0[];   // 0x000000014166C7F0

struct RefCount_140804030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;    // 0x08
    std::atomic<long> nWeaks;   // 0x0C
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_140804030
{
    void** pVtbl;                           // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union
    {
        Value_140804030 tValue;             // 0x10
    };

    RefCountObj_140804030(Owner_140804030* pOwner);
    ~RefCountObj_140804030() {}
};

struct SharedPtr_140804030
{
    Value_140804030* pValue;                // 0x00
    RefCount_140804030* pRep;               // 0x08

    ~SharedPtr_140804030()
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

struct Owner_140804030
{
    char unk0x00000[0x2DA0];
    void* p2DB8;                            // 0x2DA0
    char unk0x02DC0[0xEEB8 - 0x2DA8];
    int nEEC8;                              // 0xEEB8
    int nEECC;                              // 0xEEBC
    char unk0x0EED0[0x25F80 - 0xEEC0];
    SharedPtr_140804030 tValue;             // 0x25F80
};

inline RefCountObj_140804030::RefCountObj_140804030(Owner_140804030* pOwner)
{
    nUses = 1;
    nWeaks = 1;
    pVtbl = g_000000014166C7F0;
    new (&tValue) Value_140804030(pOwner, pOwner->p2DB8, pOwner->nEEC8, pOwner->nEECC);
}

// Makes a new shared value from the owner's settings and drops the old one.
// 0x0000000140804030
void sub_0000000140804030(Owner_140804030* pThis)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140804030), 0x10);
    RefCountObj_140804030* pNew = pMemory ? new (pMemory) RefCountObj_140804030(pThis) : nullptr;
    SharedPtr_140804030 tOld;
    tOld.pRep = pThis->tValue.pRep;
    pThis->tValue.pValue = &pNew->tValue;
    pThis->tValue.pRep = (RefCount_140804030*)pNew;
}
