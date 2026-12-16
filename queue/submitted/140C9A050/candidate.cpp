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
struct Buffer_140C9A050
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C9A050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C9A050
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_140C9A050
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_140C9A050()
    {
        Held_140C9A050* pHeld = tTagged.bHeap ? (Held_140C9A050*)(tTagged.nValue & ~1ull) : (Held_140C9A050*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140C9A050
{
    Node_140C9A050* pNext;   // 0x00
    Buffer_140C9A050 tBuffer08;   // 0x8
    char aPad20[0x10];
    Function_140C9A050 tFunction30;   // 0x30
};

// A chained hash table: its bucket count and bucket array.
struct Map_140C9A050
{
    unsigned long long nBuckets;   // 0x00
    Node_140C9A050** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140C9A050
void sub_0000000140C9A050(Map_140C9A050* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140C9A050* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140C9A050* pNext = pNode->pNext;
                pNode->~Node_140C9A050();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
