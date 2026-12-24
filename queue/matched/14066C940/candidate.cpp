#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_14066C940
{
    const void* pVtbl;               // 0x00
    void* pUnknown08;                // 0x08
    void* pData;                     // 0x10
    unsigned long long nCount;       // 0x18
    long long nCapacity;             // 0x20, negative: storage not owned
};
extern const char g_000000014165B6A8[];   // 0x000000014165B6A8

// Scalar deleting destructor: sets the vtable, frees the owned buffer, then frees the object when bit 0 is set.
// 0x000000014066C940
Object_14066C940* sub_000000014066C940(Object_14066C940* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014165B6A8;
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
