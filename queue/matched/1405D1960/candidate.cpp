#include "D2R/Allocator.h"
void Release(void* pMember);   // 0x00000001405D3480
// iblis: differs the member is passed in rcx

struct Owner_1405D1960
{
    void* pVtbl;                            // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor: releases the member at 0x08, then frees through the default allocator when bit 0 is set.
// 0x00000001405D1960
Owner_1405D1960* sub_00000001405D1960(Owner_1405D1960* pObject, unsigned int nFlags)
{
    if (pObject->pMember)
        Release(pObject->pMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
