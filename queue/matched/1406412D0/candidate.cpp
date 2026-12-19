#include "D2R/Allocator.h"
void sub_0000000140642DF0(void* pMember);   // 0x0000000140642DF0
// iblis: differs the member is passed in rcx

struct Owner_1406412D0
{
    void* pVtbl;                            // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor: releases the member at 0x08, then frees through the default allocator when bit 0 is set.
// 0x00000001406412D0
Owner_1406412D0* sub_00000001406412D0(Owner_1406412D0* pObject, unsigned int nFlags)
{
    if (pObject->pMember)
        sub_0000000140642DF0(pObject->pMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
