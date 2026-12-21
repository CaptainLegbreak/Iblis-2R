#include "D2R/Allocator.h"

#include <intrin.h>

struct RefCount_141395AD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_141395AD0
{
    void* pUnknown;
};

struct __declspec(novtable) CountBase_141395AD0
{
    virtual void Slot0() = 0;
    volatile long nUses;
    volatile long nWeaks;

    CountBase_141395AD0() : nUses(1), nWeaks(1) {}
};

struct Block_141395AD0 : CountBase_141395AD0
{
    void Slot0() override;          // 0x00000001400784A0
    virtual void Slot1();           // 0x0000000140087430
    virtual void Destroy();         // 0x000000014005F410
    virtual void DeleteThis();      // 0x0000000140087400
    Payload_141395AD0 tPayload;

    Block_141395AD0() {}
};

struct Owner_141395AD0
{
    char aPad[0x28];
    Payload_141395AD0* pPayload;            // 0x28
    RefCount_141395AD0* pRep;               // 0x30
};

// Returns the shared payload, creating it (with its reference-count block) on first use.
// 0x0000000141395AD0
Payload_141395AD0* sub_0000000141395AD0(Owner_141395AD0* pThis)
{
    if (!pThis->pPayload)
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
        Block_141395AD0* pBlock = pMemory ? new (pMemory) Block_141395AD0() : nullptr;
        RefCount_141395AD0* pOld = pThis->pRep;
        pThis->pPayload = &pBlock->tPayload;
        pThis->pRep = reinterpret_cast<RefCount_141395AD0*>(pBlock);
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
    return pThis->pPayload;
}
