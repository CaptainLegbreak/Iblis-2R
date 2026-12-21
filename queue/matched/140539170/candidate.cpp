// Erases the node an iterator points at from a chained hash map (destroying its value first) and returns an iterator
// to the node after it (or the end when the node is not in its bucket).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_0000000140539B50;
Object_0000000140539B50* sub_0000000140539B50(Object_0000000140539B50* pObject);   // 0x0000000140539B50

struct Node_140539170
{
    Node_140539170* pNext;                      // 0x00
};
struct Iterator_140539170
{
    Node_140539170* pNode;                      // 0x00
    Node_140539170** ppBucket;                  // 0x08
    Node_140539170** ppEnd;                     // 0x10

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};
struct Map_140539170
{
    unsigned long long nBuckets;                // 0x00
    Node_140539170** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_140539170 End()
    {
        Iterator_140539170 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_140539170 Erase(Iterator_140539170 tWhere);
};

// 0x0000000140539170
Iterator_140539170 Map_140539170::Erase(Iterator_140539170 tWhere)
{
    Node_140539170** ppBucket = tWhere.ppBucket;
    Node_140539170* pPrev = (Node_140539170*)ppBucket;
    for (Node_140539170* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_140539170 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            tNext.Advance();
            Node_140539170* pAfter = pNode->pNext;
            sub_0000000140539B50((Object_0000000140539B50*)pNode);
            sub_0000000140BB4BD0()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tNext;
        }
        pPrev = pNode;
    }
    return End();
}
