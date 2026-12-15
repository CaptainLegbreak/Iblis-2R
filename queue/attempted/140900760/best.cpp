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
struct Held_140900760
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_140900760
{
    Tagged14005F1C0 tTagged;   // 0x00

    ~Function_140900760()
    {
        Held_140900760* pHeld = tTagged.bHeap ? (Held_140900760*)(tTagged.nValue & ~1ull) : (Held_140900760*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A hash node: the chain link, the key, then the value.
struct Node_140900760
{
    Node_140900760* pNext;   // 0x00
    char aKey08[0x8];
    Function_140900760 tValue;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_140900760
{
    unsigned long long nBuckets;   // 0x00
    Node_140900760** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140900760
void sub_0000000140900760(Map_140900760* pMap)
{
    Node_140900760** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            Node_140900760* pNode = ppBuckets[nBucket];
            while (pNode)
            {
                Node_140900760* pNext = pNode->pNext;
                pNode->tValue.~Function_140900760();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets = pMap->ppBuckets;
        }
        sub_0000000140BB4BD0()->Free(ppBuckets);
        pMap->ppBuckets = nullptr;
    }
}
