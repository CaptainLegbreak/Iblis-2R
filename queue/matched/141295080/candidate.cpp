// Ported by tools/clone_port.py from the verified 0x0000000140B8FBA0 (sub_0000000140B8FBA0): the same code once relocations are masked.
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
struct Buffer_140B8FBA0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140B8FBA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_0000000140B8F7D0(void* pObject);   // 0x0000000140B8F7D0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// An entry member with its own out-of-line destructor.
struct Member140B8F7D0_140B8FBA0
{
    unsigned long long nFirst;

    ~Member140B8F7D0_140B8FBA0()
    {
        sub_0000000140B8F7D0((void*)this);
    }
};

// A hash node: the chain link, then the entry.
struct Node_140B8FBA0
{
    Node_140B8FBA0* pNext;   // 0x00
    Buffer_140B8FBA0 tBuffer08;   // 0x8
    char aPad20[0x10];
    Member140B8F7D0_140B8FBA0 tMember30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140B8FBA0
{
    unsigned long long nBuckets;   // 0x00
    Node_140B8FBA0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141295080
void sub_0000000141295080(Map_140B8FBA0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140B8FBA0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140B8FBA0* pNext = pNode->pNext;
                pNode->~Node_140B8FBA0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
