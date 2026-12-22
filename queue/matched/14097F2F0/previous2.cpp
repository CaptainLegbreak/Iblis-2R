#include "D2R/Allocator.h"
void sub_000000014094F860(void* pMember);   // 0x000000014094F860
// iblis: differs the member is passed in rcx

struct Owner_14097F2F0
{
    void* pVtbl;                            // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor: releases the member at 0x08, then frees through the default allocator when bit 0 is set.
// 0x000000014097F2F0
Owner_14097F2F0* sub_000000014097F2F0(Owner_14097F2F0* pObject, unsigned int nFlags)
{
    if (pObject->pMember)
        sub_000000014094F860(pObject->pMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
