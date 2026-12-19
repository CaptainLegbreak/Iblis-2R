#include "D2R/Allocator.h"
void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs the member is passed in rcx

struct Owner_1409504F0
{
    void* pVtbl;                            // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor: releases the member at 0x08, then frees through the default allocator when bit 0 is set.
// 0x00000001409504F0
Owner_1409504F0* sub_00000001409504F0(Owner_1409504F0* pObject, unsigned int nFlags)
{
    if (pObject->pMember)
        sub_00000001408F7D90(pObject->pMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
