#include "D2R/Allocator.h"
struct ListNode_0000000140AC3DC0
{
    ListNode_0000000140AC3DC0* pNext;
    ListNode_0000000140AC3DC0* pPrev;
};

struct Object_0000000140AC3DC0
{
    const void* pVtbl;
    unsigned char aData[0x50];
    ListNode_0000000140AC3DC0 tNode;   // 0x58
};
extern void* g_000000014168A150[];   // 0x000000014168A150

// Scalar deleting destructor: unlinks the object from its list, sets the base vtable, then frees when bit 0 is set.
// 0x0000000140AC3DC0
Object_0000000140AC3DC0* sub_0000000140AC3DC0(Object_0000000140AC3DC0* pObject, unsigned int nFlags)
{
    ListNode_0000000140AC3DC0* pNode = &pObject->tNode;
    pNode->pPrev->pNext = pNode->pNext;
    pNode->pNext->pPrev = pNode->pPrev;
    pObject->pVtbl = (const char*)g_000000014168A150;
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
