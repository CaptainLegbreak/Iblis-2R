struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

// A 16-byte element.
struct Element_1404D6DD0
{
    unsigned long long anWords[2];
};

// An array of elements: destroys them, then frees the storage through the engine allocator unless the capacity is negative (borrowed storage), and forgets the pointer.
struct Buffer_1404D6DD0
{
    Element_1404D6DD0* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1404D6DD0()
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pData, (SharedPtr_1404D9940*)(pData + nSize));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1404D6DD0
{
    Node_1404D6DD0* pNext;   // 0x00
    char aPad08[0x8];
    Buffer_1404D6DD0 tBuffer10;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_1404D6DD0
{
    unsigned long long nBuckets;   // 0x00
    Node_1404D6DD0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001404D6DD0
void sub_00000001404D6DD0(Map_1404D6DD0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1404D6DD0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1404D6DD0* pNext = pNode->pNext;
                pNode->~Node_1404D6DD0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
