#include "D2R/Allocator.h"
struct ListNode_0000000140B3DD80
{
    ListNode_0000000140B3DD80* pNext;
    ListNode_0000000140B3DD80* pPrev;
};

struct Object_0000000140B3DD80
{
    const void* pVtbl;
    unsigned char aData[0x50];
    ListNode_0000000140B3DD80 tNode;   // 0x58
};
extern void* g_0000000141777478[];   // 0x0000000141777478

// Scalar deleting destructor: unlinks the object from its list, sets the base vtable, then frees when bit 0 is set.
// 0x0000000140B3DD80
Object_0000000140B3DD80* sub_0000000140B3DD80(Object_0000000140B3DD80* pObject, unsigned int nFlags)
{
    ListNode_0000000140B3DD80* pNode = &pObject->tNode;
    pNode->pPrev->pNext = pNode->pNext;
    pNode->pNext->pPrev = pNode->pPrev;
    pObject->pVtbl = (const char*)g_0000000141777478;
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
