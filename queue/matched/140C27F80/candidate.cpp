#include <cstring>

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs verified initializer return is unused.

// The heap object 0x14075F1C0 sets up; slot 1 allocates.
struct Heap_140C27F80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_0000000140C281F0
{
    void* pData;                            // 0x00
    int nSize;                              // 0x08
    void* pKey;                             // 0x10
    Node_0000000140C281F0* pNext;          // 0x18
    Node_0000000140C281F0* pPrev;          // 0x20
};

struct List_0000000140C281F0
{
    unsigned int nCapacity;                 // 0x00
    unsigned int nTotalSize;                     // 0x04
    int nCount;                             // 0x08
    char pad0C[0xC];
    int nMaxCount;                          // 0x18
    char pad1C[4];
    Node_0000000140C281F0* pHead;          // 0x20
    Node_0000000140C281F0* pTail;          // 0x28
    Node_0000000140C281F0* pFreeHead;      // 0x30
    Node_0000000140C281F0* pFreeTail;      // 0x38
    void (*pfnRelease)(Node_0000000140C281F0* pEntry);    // 0x40
    int nRequests;                          // 0x48
    int nAllocations;                       // 0x4C
};

Node_0000000140C281F0* sub_0000000140C28090(List_0000000140C281F0* pQueue, unsigned int nSize);   // 0x0000000140C28090
// iblis: differs same list and node as Queue_140C28090/Node_140C28090, under 0x140C28110's names
void sub_0000000140C28110(List_0000000140C281F0* pCache, Node_0000000140C281F0* pEntry);   // 0x0000000140C28110

// 0x140C28090's body, inlined by LTCG at the retry.
inline Node_0000000140C281F0* Acquire_140C27F80(List_0000000140C281F0* pQueue, unsigned int nSize)
{
    if (pQueue->nCount == pQueue->nMaxCount)
        return 0;
    if (pQueue->nTotalSize + nSize > pQueue->nCapacity)
        return 0;
    Node_0000000140C281F0* pNode = pQueue->pFreeHead;
    if (!pNode)
    {
        pNode = 0;
    }
    else
    {
        Node_0000000140C281F0* pNext = pNode->pNext;
        pQueue->pFreeHead = pNext;
        if (pNext)
            pNext->pPrev = 0;
        else
            pQueue->pFreeTail = 0;
        pNode->pNext = 0;
        pNode->pPrev = 0;
    }
    if (!pQueue->pTail)
    {
        pQueue->pHead = pNode;
        pQueue->pTail = pNode;
    }
    else
    {
        pQueue->pTail->pNext = pNode;
        pNode->pPrev = pQueue->pTail;
        pQueue->pTail = pNode;
    }
    ++pQueue->nCount;
    pQueue->nTotalSize += nSize;
    return pNode;
}

// Takes a node for nSize bytes, evicting the oldest entries until one fits, and gives it fresh zeroed memory.
// 0x0000000140C27F80
Node_0000000140C281F0* sub_0000000140C27F80(List_0000000140C281F0* pCache, unsigned int nSize, void* pKey)
{
    ++pCache->nRequests;
    ++pCache->nAllocations;
    Node_0000000140C281F0* pNode = sub_0000000140C28090(pCache, nSize);
    while (!pNode)
    {
        sub_0000000140C28110(pCache, nullptr);
        pNode = Acquire_140C27F80(pCache, nSize);
    }
    sub_000000014075F1C0();
    void* pData = reinterpret_cast<Heap_140C27F80*>((char*)&allocator)->Allocate(nSize, 1);
    memset(pData, 0, nSize);
    pNode->pData = pData;
    pNode->pKey = pKey;
    pNode->nSize = nSize;
    return pNode;
}
