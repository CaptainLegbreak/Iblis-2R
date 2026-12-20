struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_14084BD50;
void sub_000000014084BD50(Owner_14084BD50* pThis);   // 0x000000014084BD50

struct Node_141376220
{
    Node_141376220* pNext;           // 0x00
    char aValue[8];                  // 0x08: the value 0x14084BD50 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141376220
{
    Node_141376220* pNode;
    Node_141376220** ppBucket;
    Node_141376220** ppEnd;

    Iterator_141376220& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

struct HashMap_141376220
{
    unsigned long long nBuckets;     // 0x00
    Node_141376220** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_141376220 End()
    {
        Iterator_141376220 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_141376220 Erase(Iterator_141376220 tWhere);
};

// Erases the node the iterator points at and returns an iterator to the next one (the end when it is not found).
// 0x0000000141376220
Iterator_141376220 HashMap_141376220::Erase(Iterator_141376220 tWhere)
{
    Node_141376220* pPrev = (Node_141376220*)tWhere.ppBucket;
    for (Node_141376220* pNode = *tWhere.ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_141376220 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = tWhere.ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            Iterator_141376220& tResult = ++tNext;
            Node_141376220* pAfter = pNode->pNext;
            sub_000000014084BD50((Owner_14084BD50*)pNode->aValue);
            sub_0000000140BB4BD0()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tResult;
        }
        pPrev = pNode;
    }
    return End();
}
