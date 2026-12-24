#include "D2R/Allocator.h"

#include <intrin.h>

struct RefCount_141306E30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_141306E30
{
    void* pUnknown;
};

struct __declspec(novtable) CountBase_141306E30
{
    virtual void Slot0() = 0;
    volatile long nUses;
    volatile long nWeaks;

    CountBase_141306E30() : nUses(1), nWeaks(1) {}
};

struct Block_141306E30 : CountBase_141306E30
{
    void Slot0() override;          // 0x00000001400784A0
    virtual void Slot1();           // 0x0000000140078600
    virtual void Destroy();         // 0x0000000140063C80
    virtual void DeleteThis();      // 0x00000001400785D0
    Payload_141306E30 tPayload;

    Block_141306E30() {}
};

struct Owner_141306E30
{
    char aPad[0x48];
    Payload_141306E30* pPayload;            // 0x48
    RefCount_141306E30* pRep;               // 0x50
};

// Returns the shared payload, creating it (with its reference-count block) on first use.
// 0x0000000141306E30
Payload_141306E30* sub_0000000141306E30(Owner_141306E30* pThis)
{
    if (!pThis->pPayload)
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
        Block_141306E30* pBlock = pMemory ? new (pMemory) Block_141306E30() : nullptr;
        RefCount_141306E30* pOld = pThis->pRep;
        pThis->pPayload = &pBlock->tPayload;
        pThis->pRep = reinterpret_cast<RefCount_141306E30*>(pBlock);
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
