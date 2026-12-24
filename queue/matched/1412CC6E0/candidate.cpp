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
struct Held_1412CC6E0
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_1412CC6E0
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_1412CC6E0()
    {
        Held_1412CC6E0* pHeld = tTagged.bHeap ? (Held_1412CC6E0*)(tTagged.nValue & ~1ull) : (Held_1412CC6E0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1412CC6E0
{
    Node_1412CC6E0* pNext;   // 0x00
    char aKey08[0x18];   // 0x08
    Function_1412CC6E0 tFunction20;   // 0x20
};

// A chained hash table: its bucket count and bucket array.
struct Map_1412CC6E0
{
    unsigned long long nBuckets;   // 0x00
    Node_1412CC6E0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001412CC6E0
void sub_00000001412CC6E0(Map_1412CC6E0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1412CC6E0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1412CC6E0* pNext = pNode->pNext;
                pNode->~Node_1412CC6E0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
