struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14013FFA0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14013FFA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1400940E0;
void sub_00000001400940E0(Object_1400940E0* pThis);   // 0x00000001400940E0

// An entry member with its own out-of-line destructor.
struct Member1400940E0_14013FFA0
{
    unsigned long long nFirst;

    ~Member1400940E0_14013FFA0()
    {
        sub_00000001400940E0((Object_1400940E0*)this);
    }
};

// A hash node: the chain link, then the entry.
struct Node_14013FFA0
{
    Node_14013FFA0* pNext;   // 0x00
    Buffer_14013FFA0 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member1400940E0_14013FFA0 tMember30;   // 0x30
};

struct Iterator_14013FFA0
{
    Node_14013FFA0* pNode;          // 0x00
    Node_14013FFA0** ppBucket;      // 0x08
    Node_14013FFA0** ppEnd;         // 0x10

    Iterator_14013FFA0& operator++()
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
        return *this;
    }
};

// A chained hash table: its bucket count, bucket array and element count.
struct Map_14013FFA0
{
    unsigned long long nBuckets;    // 0x00
    Node_14013FFA0** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_14013FFA0 Erase(const Iterator_14013FFA0& tWhere);
    Iterator_14013FFA0 End()
    {
        Iterator_14013FFA0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x000000014013FFA0
Iterator_14013FFA0 Map_14013FFA0::Erase(const Iterator_14013FFA0& tWhere)
{
    Node_14013FFA0** ppBucket = tWhere.ppBucket;
    Node_14013FFA0** ppLink = ppBucket;
    for (Node_14013FFA0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_14013FFA0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_14013FFA0* pNext = pNode->pNext;
            pNode->~Node_14013FFA0();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
