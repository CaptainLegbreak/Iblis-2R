struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_141352000;
void sub_0000000141352000(Object_141352000* pThis);   // 0x0000000141352000

struct Node_1413585E0
{
    Node_1413585E0* pNext;           // 0x00
    char aKey[8];                    // 0x08
    char aValue[8];                  // 0x10: the value 0x141352000 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413585E0
{
    Node_1413585E0* pNode;
    Node_1413585E0** ppBucket;
    Node_1413585E0** ppEnd;

    Iterator_1413585E0& operator++()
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

struct HashMap_1413585E0
{
    unsigned long long nBuckets;     // 0x00
    Node_1413585E0** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1413585E0 End()
    {
        Iterator_1413585E0 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1413585E0 Erase(Iterator_1413585E0 tWhere);
};

// Erases the node the iterator points at and returns an iterator to the next one (the end when it is not found).
// 0x00000001413585E0
Iterator_1413585E0 HashMap_1413585E0::Erase(Iterator_1413585E0 tWhere)
{
    Node_1413585E0* pPrev = (Node_1413585E0*)tWhere.ppBucket;
    for (Node_1413585E0* pNode = *tWhere.ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1413585E0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = tWhere.ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            Iterator_1413585E0& tResult = ++tNext;
            Node_1413585E0* pAfter = pNode->pNext;
            sub_0000000141352000((Object_141352000*)pNode->aValue);
            sub_0000000140BB4BD0()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tResult;
        }
        pPrev = pNode;
    }
    return End();
}
