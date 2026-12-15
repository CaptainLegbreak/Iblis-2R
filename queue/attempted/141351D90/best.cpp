struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_141351D90
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_141351D90
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_141351D90()
    {
        Held_141351D90* pHeld = tTagged.bHeap ? (Held_141351D90*)(tTagged.nValue & ~1ull) : (Held_141351D90*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A hash node: the chain link, the key, then the value.
struct Node_141351D90
{
    Node_141351D90* pNext;   // 0x00
    char aKey08[0x18];
    Function_141351D90 tValue;   // 0x20
};

// A chained hash table: its bucket count and bucket array.
struct Map_141351D90
{
    unsigned long long nBuckets;   // 0x00
    Node_141351D90** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000141351D90
void sub_0000000141351D90(Map_141351D90* pMap)
{
    Node_141351D90** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            Node_141351D90* pNode = ppBuckets[nBucket];
            while (pNode)
            {
                Node_141351D90* pNext = pNode->pNext;
                pNode->tValue.~Function_141351D90();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets = pMap->ppBuckets;
        }
        sub_0000000140BB4BD0()->Free(ppBuckets);
        pMap->ppBuckets = nullptr;
    }
}
