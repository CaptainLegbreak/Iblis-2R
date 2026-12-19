// Ported by tools/clone_port.py from the verified 0x000000014084BAD0 (sub_000000014084BAD0): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_14084BAD0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Owner_14088C9A0;
void sub_000000014088C9A0(Owner_14088C9A0* pThis);   // 0x000000014088C9A0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Node_14084BAD0
{
    Node_14084BAD0* pNext;                  // 0x00
    char aValue[1];                         // 0x08, destroyed by 0x14088C9A0
};

struct Table_14084BAD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14084BAD0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014088C750
void sub_000000014088C750(Table_14084BAD0* pThis)
{
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14084BAD0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14084BAD0* pNext = pNode->pNext;
            sub_000000014088C9A0((Owner_14088C9A0*)pNode->aValue);
            FreeMemory_14084BAD0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14084BAD0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
