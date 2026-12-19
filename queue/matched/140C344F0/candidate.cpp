#include "D2R/Allocator.h"
extern const char g_00000001418044C8[];   // 0x00000001418044C8

struct IOwner_140C344F0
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

struct Object_140C344F0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_140C344F0* pOwner;               // 0x10
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, hands its id back to the owner
// through the owner's slot 8, then frees the object when asked to.
// 0x0000000140C344F0
Object_140C344F0* sub_0000000140C344F0(Object_140C344F0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001418044C8;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
