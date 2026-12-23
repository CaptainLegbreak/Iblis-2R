struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

// A 16-byte element.
struct Element_140545620
{
    unsigned long long anWords[2];
};

// An array of elements: destroys them, then frees the storage through the engine allocator unless the capacity is negative (borrowed storage), and forgets the pointer.
struct Buffer_140545620
{
    Element_140545620* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140545620()
    {
        sub_0000000140548190((SharedPtr_140548190*)pData, (SharedPtr_140548190*)(pData + nSize));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140545620
{
    Node_140545620* pNext;   // 0x00
    char aPad08[0x8];
    Buffer_140545620 tBuffer10;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_140545620
{
    unsigned long long nBuckets;   // 0x00
    Node_140545620** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140545620
void sub_0000000140545620(Map_140545620* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140545620* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140545620* pNext = pNode->pNext;
                pNode->~Node_140545620();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
