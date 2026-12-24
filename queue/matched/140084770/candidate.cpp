struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140084770
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140084770()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140083490;
void sub_0000000140083490(Object_140083490* pThis);   // 0x0000000140083490

// An entry member with its own out-of-line destructor.
struct Member140083490_140084770
{
    unsigned long long nFirst;

    ~Member140083490_140084770()
    {
        sub_0000000140083490((Object_140083490*)this);
    }
};

// A hash node: the chain link, then the entry.
struct Node_140084770
{
    Node_140084770* pNext;   // 0x00
    Buffer_140084770 tBuffer08;   // 0x8
    char aPad20[0x10];
    Buffer_140084770 tBuffer30;   // 0x30
};

struct Iterator_140084770
{
    Node_140084770* pNode;          // 0x00
    Node_140084770** ppBucket;      // 0x08
    Node_140084770** ppEnd;         // 0x10

    Iterator_140084770& operator++()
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
struct Map_140084770
{
    unsigned long long nBuckets;    // 0x00
    Node_140084770** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_140084770 Erase(const Iterator_140084770& tWhere);
    Iterator_140084770 End()
    {
        Iterator_140084770 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x0000000140084770
Iterator_140084770 Map_140084770::Erase(const Iterator_140084770& tWhere)
{
    Node_140084770** ppBucket = tWhere.ppBucket;
    Node_140084770** ppLink = ppBucket;
    for (Node_140084770* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_140084770 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_140084770* pNext = pNode->pNext;
            pNode->~Node_140084770();
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
