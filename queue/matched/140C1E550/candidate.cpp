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
struct Buffer_140C1E550
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C1E550()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C1E550
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_140C1E550
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_140C1E550()
    {
        Held_140C1E550* pHeld = tTagged.bHeap ? (Held_140C1E550*)(tTagged.nValue & ~1ull) : (Held_140C1E550*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140C1E550
{
    Node_140C1E550* pNext;   // 0x00
    Buffer_140C1E550 tBuffer08;   // 0x8
    char aPad20[0x10];
    Function_140C1E550 tFunction30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140C1E550
{
    unsigned long long nBuckets;   // 0x00
    Node_140C1E550** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140C1E550
void sub_0000000140C1E550(Map_140C1E550* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140C1E550* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140C1E550* pNext = pNode->pNext;
                pNode->~Node_140C1E550();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
