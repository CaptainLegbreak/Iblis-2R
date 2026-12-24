struct Node_140C28090
{
    char _unk0x00[0x18];
    Node_140C28090* pNext;          // 0x18
    Node_140C28090* pPrev;          // 0x20
};

struct Queue_140C28090
{
    unsigned int nCapacity;         // 0x00
    unsigned int nUsed;             // 0x04
    int nCount;                     // 0x08
    char _unk0x0C[0xC];
    int nMaxCount;                  // 0x18
    char _unk0x1C[4];
    Node_140C28090* pHead;          // 0x20
    Node_140C28090* pTail;          // 0x28
    Node_140C28090* pFreeHead;      // 0x30
    Node_140C28090* pFreeTail;      // 0x38
};

// 0x0000000140C28090
Node_140C28090* sub_0000000140C28090(Queue_140C28090* pQueue, unsigned int nSize)
{
    if (pQueue->nCount == pQueue->nMaxCount)
        return 0;
    if (pQueue->nUsed + nSize > pQueue->nCapacity)
        return 0;
    Node_140C28090* pNode = 0;
    Node_140C28090* pFree = pQueue->pFreeHead;
    if (pFree)
    {
        Node_140C28090* pNext = pFree->pNext;
        pQueue->pFreeHead = pNext;
        if (pNext)
            pNext->pPrev = 0;
        else
            pQueue->pFreeTail = 0;
        pFree->pNext = 0;
        pFree->pPrev = 0;
        pNode = pFree;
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
    pQueue->nUsed += nSize;
    return pNode;
}
