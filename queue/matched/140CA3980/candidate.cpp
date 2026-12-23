// iblis: std:c++17
// Sets a node pool up: records its id, owner and size, makes sure the 50 MB heap exists, allocates the nodes from
// the global allocator, zeroes them, links them into a doubly linked free list and points the free list's head and
// tail at the first and last nodes.
#include <new>

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct GlobalAllocator_140CA3980
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct PoolNode_140CA3980
{
    void* pValue;                           // 0x00
    int nValue;                             // 0x08
    void* pOwner;                           // 0x10
    PoolNode_140CA3980* pNext;              // 0x18
    PoolNode_140CA3980* pPrev;              // 0x20
};

struct Pool_140CA3980
{
    int nId;                                // 0x00
    int nUsed;                              // 0x04
    int nActive;                            // 0x08
    PoolNode_140CA3980* pNodes;             // 0x10
    unsigned int nNodes;                    // 0x18
    void* pUsedHead;                        // 0x20
    void* pUsedTail;                        // 0x28
    PoolNode_140CA3980* pFreeHead;          // 0x30
    PoolNode_140CA3980* pFreeTail;          // 0x38
    void* pContext;                         // 0x40
    void* pUnknown48;                       // 0x48
};

// 0x0000000140CA3980
void sub_0000000140CA3980(Pool_140CA3980* pPool, int nId, void* pContext, unsigned int nNodes)
{
    pPool->nId = nId;
    pPool->nUsed = 0;
    pPool->pContext = pContext;
    pPool->nNodes = nNodes;
    sub_00000001407D0100();

    const unsigned long long nCount = pPool->nNodes;
    void* pMemory = reinterpret_cast<GlobalAllocator_140CA3980*>((char*)&allocator)->Allocate(nCount * sizeof(PoolNode_140CA3980), 8);
    pPool->pNodes = new (pMemory) PoolNode_140CA3980[nCount]();

    for (unsigned int i = 0; i < pPool->nNodes; ++i)
    {
        PoolNode_140CA3980* pNode = &pPool->pNodes[i];
        if (i < pPool->nNodes - 1)
            pNode->pNext = &pPool->pNodes[i + 1];
        if (i != 0)
            pNode->pPrev = &pPool->pNodes[i - 1];
        pNode->pValue = nullptr;
        pNode->nValue = 0;
        pNode->pOwner = nullptr;
    }

    pPool->nActive = 0;
    pPool->pUsedHead = nullptr;
    pPool->pUsedTail = nullptr;
    pPool->pUnknown48 = nullptr;
    pPool->pFreeTail = &pPool->pNodes[pPool->nNodes - 1];
    pPool->pFreeHead = pPool->pNodes;
}
