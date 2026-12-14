extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct Key_1413722F0
{
    const char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
};

struct Node_1413722F0
{
    Node_1413722F0* pNext;              // 0x00
    const char* pData;                  // 0x08
    unsigned long long nSize;           // 0x10
};

struct Map_1413722F0
{
    Node_1413722F0* FindBefore(Node_1413722F0* pHead, Key_1413722F0 tKey);
};

inline int Compare_1413722F0(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
    if (nCount)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult)
        {
            return nResult;
        }
    }
    return (int)(nLeft - nRight);
}

// Walks a singly linked chain from pHead and returns the link just before the node whose text equals tKey
// (or the last node when none does).
// 0x00000001413722F0
Node_1413722F0* Map_1413722F0::FindBefore(Node_1413722F0* pHead, Key_1413722F0 tKey)
{
    Node_1413722F0* pPrev = pHead;
    for (Node_1413722F0* pNode = pHead->pNext; pNode; pNode = pNode->pNext)
    {
        if (Compare_1413722F0(tKey.pData, tKey.nSize, pNode->pData, pNode->nSize) == 0)
        {
            break;
        }
        pPrev = pNode;
    }
    return pPrev;
}
