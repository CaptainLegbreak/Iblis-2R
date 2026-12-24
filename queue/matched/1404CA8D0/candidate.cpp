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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_00000001404CB2B0;
Object_00000001404CB2B0* sub_00000001404CB2B0(Object_00000001404CB2B0* pObject);   // 0x00000001404CB2B0

struct Node_1404CA8D0
{
    Node_1404CA8D0* pNext;                      // 0x00
};
struct Iterator_1404CA8D0
{
    Node_1404CA8D0* pNode;                      // 0x00
    Node_1404CA8D0** ppBucket;                  // 0x08
    Node_1404CA8D0** ppEnd;                     // 0x10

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
struct Map_1404CA8D0
{
    unsigned long long nBuckets;                // 0x00
    Node_1404CA8D0** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_1404CA8D0 End()
    {
        Iterator_1404CA8D0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1404CA8D0 Erase(Iterator_1404CA8D0 tWhere);
};

// 0x00000001404CA8D0
Iterator_1404CA8D0 Map_1404CA8D0::Erase(Iterator_1404CA8D0 tWhere)
{
    Node_1404CA8D0** ppBucket = tWhere.ppBucket;
    Node_1404CA8D0* pPrev = (Node_1404CA8D0*)ppBucket;
    for (Node_1404CA8D0* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1404CA8D0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            tNext.Advance();
            Node_1404CA8D0* pAfter = pNode->pNext;
            sub_00000001404CB2B0((Object_00000001404CB2B0*)pNode);
            sub_0000000140B3AC60()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tNext;
        }
        pPrev = pNode;
    }
    return End();
}
