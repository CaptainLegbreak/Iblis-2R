// 0x0000000141349E30  erases a key from a hash map of queues: drains and frees the node's queue, then unlinks it
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Queue_141346BB0;
void sub_0000000141346BB0(Queue_141346BB0* pThis);   // 0x0000000141346BB0
struct QueueNode_141349E30;
void sub_000000014134A530(Queue_141346BB0* pQueue, QueueNode_141349E30* pTop);   // 0x000000014134A530

struct Pool140C0AF10;
void sub_0000000140C0AF10(Pool140C0AF10* pThis);   // 0x0000000140C0AF10

struct alignas(16) Head_141349E30
{
    QueueNode_141349E30* pTop;              // 0x00
    long long nTag;                         // 0x08
};

struct Node_141349E30
{
    Node_141349E30* pNext;                  // 0x00
    char pad08[8];
    unsigned long long nKey;                // 0x10
    char pad18[8];
    char aQueue[0x10];                      // 0x20
    Head_141349E30 tHead;                   // 0x30
    char aPool[0x10];                       // 0x40

    void Destroy()
    {
        sub_0000000141346BB0((Queue_141346BB0*)aQueue);
        struct { QueueNode_141349E30* pTop; long long nTag; } tCurrent = {};
        _InterlockedCompareExchange128((long long volatile*)&tHead, 0, 0, (long long*)&tCurrent);
        sub_000000014134A530((Queue_141346BB0*)aQueue, tCurrent.pTop);
        sub_0000000140C0AF10((Pool140C0AF10*)aPool);
    }
};

inline unsigned long long Hash(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

struct Map_141349E30
{
    unsigned long long nBucketCount;        // 0x00
    Node_141349E30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    unsigned long long Erase(const unsigned long long& nKey);
};

// 0x0000000141349E30
unsigned long long Map_141349E30::Erase(const unsigned long long& nKey)
{
    if (!ppBuckets)
        return 0;
    Node_141349E30** ppLink = &ppBuckets[Hash(nKey) & (nBucketCount - 1)];
    for (Node_141349E30* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    Node_141349E30* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_141349E30* pNext = pNode->pNext;
    pNode->Destroy();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --nSize;
    return 1;
}
