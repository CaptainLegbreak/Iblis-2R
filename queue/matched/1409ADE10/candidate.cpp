
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_1409ADE10
{
    Node_1409ADE10* pNext;                  // 0x00
};

struct D2Object1409A4240Strc;
void sub_00000001409A4240(D2Object1409A4240Strc* pObject);   // 0x00000001409A4240

struct Pool_1409ADE10;
void sub_00000001409AE280(Pool_1409ADE10* pThis);   // 0x00000001409AE280
extern const char g_00000001416794D8[];   // 0x00000001416794D8

struct Pool_1409ADE10
{
    const void* pVtbl;                      // 0x00
    char pad0x08[0x28];
    IAllocator* pAllocator;                 // 0x30
    char pad0x38[0x90];
    void* pBlock;                           // 0xC8
    char pad0xD0[0x10];
    Node_1409ADE10* volatile pFree;         // 0xE0
};

// Pops the first node off the lock-free free list, or returns null when it is empty.
inline bool CompareExchange(Node_1409ADE10* volatile* ppDest, Node_1409ADE10*& pExpected, Node_1409ADE10* pDesired)
{
    Node_1409ADE10* pComparand = pExpected;
    Node_1409ADE10* pSeen = reinterpret_cast<Node_1409ADE10*>(_InterlockedCompareExchange64(
        reinterpret_cast<long long volatile*>(ppDest), reinterpret_cast<long long>(pDesired),
        reinterpret_cast<long long>(pComparand)));
    if (pSeen == pComparand)
        return true;
    pExpected = pSeen;
    return false;
}

// Pops the first node off the lock-free free list, or returns null when it is empty.
inline Node_1409ADE10* Pop(Node_1409ADE10* volatile* ppHead)
{
    Node_1409ADE10* pNode = *ppHead;
    while (pNode && !CompareExchange(ppHead, pNode, pNode->pNext))
        ;
    if (!pNode)
        return nullptr;
    pNode->pNext = nullptr;
    return pNode;
}

// Destructor (compiler-made in the original): frees every node still on the free list and the block, then runs the
// base destructor.
// 0x00000001409ADE10
void sub_00000001409ADE10(Pool_1409ADE10* pThis)
{
    pThis->pVtbl = g_00000001416794D8;
    sub_00000001409AE280(pThis);
    while (pThis->pFree)
        pThis->pAllocator->Free(Pop(&pThis->pFree));
    pThis->pAllocator->Free(pThis->pBlock);
    sub_00000001409A4240(reinterpret_cast<D2Object1409A4240Strc*>(pThis));
}
