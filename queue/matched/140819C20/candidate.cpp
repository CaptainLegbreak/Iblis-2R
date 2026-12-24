struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140819C20
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_140819C20
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_140819C20()
    {
        Held_140819C20* pHeld = tTagged.bHeap ? (Held_140819C20*)(tTagged.nValue & ~1ull) : (Held_140819C20*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140819C20
{
    Node_140819C20* pNext;   // 0x00
    char aKey08[0x10];   // 0x08
    Function_140819C20 tFunction18;   // 0x18
};

// A chained hash table: its bucket count and bucket array.
struct Map_140819C20
{
    unsigned long long nBuckets;   // 0x00
    Node_140819C20** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140819C20
void sub_0000000140819C20(Map_140819C20* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140819C20* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140819C20* pNext = pNode->pNext;
                pNode->~Node_140819C20();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
