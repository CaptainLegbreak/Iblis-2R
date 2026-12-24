struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1407DAC10;
void sub_00000001407DAC10(Owner_1407DAC10* pThis);   // 0x00000001407DAC10

struct Node_1412E75B0
{
    Node_1412E75B0* pNext;           // 0x00
    char aValue[8];                  // 0x08: the value 0x1407DAC10 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412E75B0
{
    Node_1412E75B0* pNode;
    Node_1412E75B0** ppBucket;
    Node_1412E75B0** ppEnd;

    Iterator_1412E75B0& operator++()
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

struct HashMap_1412E75B0
{
    unsigned long long nBuckets;     // 0x00
    Node_1412E75B0** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1412E75B0 End()
    {
        Iterator_1412E75B0 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1412E75B0 Erase(Iterator_1412E75B0 tWhere);
};

// Erases the node the iterator points at and returns an iterator to the next one (the end when it is not found).
// 0x00000001412E75B0
Iterator_1412E75B0 HashMap_1412E75B0::Erase(Iterator_1412E75B0 tWhere)
{
    Node_1412E75B0* pPrev = (Node_1412E75B0*)tWhere.ppBucket;
    for (Node_1412E75B0* pNode = *tWhere.ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1412E75B0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = tWhere.ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            Iterator_1412E75B0& tResult = ++tNext;
            Node_1412E75B0* pAfter = pNode->pNext;
            sub_00000001407DAC10((Owner_1407DAC10*)pNode->aValue);
            sub_0000000140B3AC60()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tResult;
        }
        pPrev = pNode;
    }
    return End();
}
