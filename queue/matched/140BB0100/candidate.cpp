#include "D2R/Allocator.h"
void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites
extern char g_0000000141717598[];   // 0x0000000141717598

struct IOwner_140BB0100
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

struct Object_140BB0100
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_140BB0100* pOwner;               // 0x10
    char _unk0x18[0x08];
    char tMember[0x20];                     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x20, then runs the base
// destructor (the base vtable, and the id handed back to the owner), then frees the object when asked to.
// 0x0000000140BB0100
Object_140BB0100* sub_0000000140BB0100(Object_140BB0100* pObject, unsigned int nFlags)
{
    Member_14006EFD0(pObject->tMember);
    pObject->pVtbl = g_0000000141717598;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
