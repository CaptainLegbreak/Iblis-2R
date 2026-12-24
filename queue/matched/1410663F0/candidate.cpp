// Ported by tools/clone_port.py from the verified 0x00000001412CD290 (HashMap_1412CD290::Erase): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Value_141066500;
struct Object_1410662E0;
void sub_00000001410662E0(Object_1410662E0** ppMessage);   // 0x00000001410662E0

struct Node_1412CD290
{
    Node_1412CD290* pNext;           // 0x00
    char aKey[8];                    // 0x08
    char aValue[8];                  // 0x10: the value 0x1410662E0 destroys
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412CD290
{
    Node_1412CD290* pNode;
    Node_1412CD290** ppBucket;
    Node_1412CD290** ppEnd;

    Iterator_1412CD290& operator++()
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

struct HashMap_1412CD290
{
    unsigned long long nBuckets;     // 0x00
    Node_1412CD290** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1412CD290 End()
    {
        Iterator_1412CD290 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1412CD290 sub_00000001410663F0(Iterator_1412CD290 tWhere);
};

// Erases the node the iterator points at and returns an iterator to the next one (the end when it is not found).
// 0x00000001410663F0
Iterator_1412CD290 HashMap_1412CD290::sub_00000001410663F0(Iterator_1412CD290 tWhere)
{
    Node_1412CD290* pPrev = (Node_1412CD290*)tWhere.ppBucket;
    for (Node_1412CD290* pNode = *tWhere.ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1412CD290 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = tWhere.ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            Iterator_1412CD290& tResult = ++tNext;
            Node_1412CD290* pAfter = pNode->pNext;
            sub_00000001410662E0((Object_1410662E0**)((Value_141066500*)pNode->aValue));
            sub_0000000140B3AC60()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tResult;
        }
        pPrev = pNode;
    }
    return End();
}
