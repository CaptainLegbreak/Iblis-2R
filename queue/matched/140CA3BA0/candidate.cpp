struct Node_140CA3BA0
{
    char _unk0x00[0x18];
    Node_140CA3BA0* pNext;          // 0x18
    Node_140CA3BA0* pPrev;          // 0x20
};

struct Queue_140CA3BA0
{
    unsigned int nCapacity;         // 0x00
    unsigned int nUsed;             // 0x04
    int nCount;                     // 0x08
    char _unk0x0C[0xC];
    int nMaxCount;                  // 0x18
    char _unk0x1C[4];
    Node_140CA3BA0* pHead;          // 0x20
    Node_140CA3BA0* pTail;          // 0x28
    Node_140CA3BA0* pFreeHead;      // 0x30
    Node_140CA3BA0* pFreeTail;      // 0x38
};

// 0x0000000140CA3BA0
Node_140CA3BA0* sub_0000000140CA3BA0(Queue_140CA3BA0* pQueue, unsigned int nSize)
{
    if (pQueue->nCount == pQueue->nMaxCount)
        return 0;
    if (pQueue->nUsed + nSize > pQueue->nCapacity)
        return 0;
    Node_140CA3BA0* pNode = 0;
    Node_140CA3BA0* pFree = pQueue->pFreeHead;
    if (pFree)
    {
        Node_140CA3BA0* pNext = pFree->pNext;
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
