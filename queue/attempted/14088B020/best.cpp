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
struct Held_14088B020
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_14088B020
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_14088B020()
    {
        Held_14088B020* pHeld = tTagged.bHeap ? (Held_14088B020*)(tTagged.nValue & ~1ull) : (Held_14088B020*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A hash node: the chain link, the key, then the value.
struct Node_14088B020
{
    Node_14088B020* pNext;   // 0x00
    char aKey08[0x10];
    Function_14088B020 tValue;   // 0x18
};

// A chained hash table: its bucket count and bucket array.
struct Map_14088B020
{
    unsigned long long nBuckets;   // 0x00
    Node_14088B020** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x000000014088B020
void sub_000000014088B020(Map_14088B020* pMap)
{
    Node_14088B020** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            Node_14088B020* pNode = ppBuckets[nBucket];
            while (pNode)
            {
                Node_14088B020* pNext = pNode->pNext;
                pNode->tValue.~Function_14088B020();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets = pMap->ppBuckets;
        }
        sub_0000000140BB4BD0()->Free(ppBuckets);
        pMap->ppBuckets = nullptr;
    }
}
