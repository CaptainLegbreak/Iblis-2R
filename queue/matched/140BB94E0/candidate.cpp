#include "D2R/Allocator.h"
extern char g_0000000141717598[];   // 0x0000000141717598

struct IOwner_140BB94E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Release(unsigned int nId);   // +0x40
};

struct Object_140BB94E0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_140BB94E0* pOwner;               // 0x10
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, hands its id back to the owner
// through the owner's slot 8, then frees the object when asked to.
// 0x0000000140BB94E0
Object_140BB94E0* sub_0000000140BB94E0(Object_140BB94E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141717598;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
