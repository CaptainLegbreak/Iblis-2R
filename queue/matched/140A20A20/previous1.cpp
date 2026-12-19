extern "C" long long _InterlockedCompareExchange64(long long volatile* pDest, long long nExchange, long long nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Node_140A20A20
{
    Node_140A20A20* pNext;                  // 0x00
};

struct D2Object140A16E50Strc;
void sub_0000000140A16E50(D2Object140A16E50Strc* pObject);   // 0x0000000140A16E50

struct Pool_140A20A20;
void sub_0000000140A20E90(Pool_140A20A20* pThis);   // 0x0000000140A20E90
extern const char g_0000000141766708[];   // 0x0000000141766708

struct Pool_140A20A20
{
    const void* pVtbl;                      // 0x00
    char pad0x08[0x28];
    IAllocator* pAllocator;                 // 0x30
    char pad0x38[0x90];
    void* pBlock;                           // 0xC8
    char pad0xD0[0x10];
    Node_140A20A20* volatile pFree;         // 0xE0
};

// Pops the first node off the lock-free free list, or returns null when it is empty.
inline bool CompareExchange(Node_140A20A20* volatile* ppDest, Node_140A20A20*& pExpected, Node_140A20A20* pDesired)
{
    Node_140A20A20* pComparand = pExpected;
    Node_140A20A20* pSeen = reinterpret_cast<Node_140A20A20*>(_InterlockedCompareExchange64(
        reinterpret_cast<long long volatile*>(ppDest), reinterpret_cast<long long>(pDesired),
        reinterpret_cast<long long>(pComparand)));
    if (pSeen == pComparand)
        return true;
    pExpected = pSeen;
    return false;
}

// Pops the first node off the lock-free free list, or returns null when it is empty.
inline Node_140A20A20* Pop(Node_140A20A20* volatile* ppHead)
{
    Node_140A20A20* pNode = *ppHead;
    while (pNode && !CompareExchange(ppHead, pNode, pNode->pNext))
        ;
    if (!pNode)
        return nullptr;
    pNode->pNext = nullptr;
    return pNode;
}

// Destructor (compiler-made in the original): frees every node still on the free list and the block, then runs the
// base destructor.
// 0x0000000140A20A20
void sub_0000000140A20A20(Pool_140A20A20* pThis)
{
    pThis->pVtbl = g_0000000141766708;
    sub_0000000140A20E90(pThis);
    while (pThis->pFree)
        pThis->pAllocator->Free(Pop(&pThis->pFree));
    pThis->pAllocator->Free(pThis->pBlock);
    sub_0000000140A16E50(reinterpret_cast<D2Object140A16E50Strc*>(pThis));
}
