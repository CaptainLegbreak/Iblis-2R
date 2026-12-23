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

struct Owner_141334470;
void sub_0000000141334470(Owner_141334470* pThis);   // 0x0000000141334470

struct Node_14084BAD0
{
    Node_14084BAD0* pNext;                  // 0x00
    char aValue[1];                         // 0x08, destroyed by 0x141334470
};

struct Member_141335840
{
    unsigned long long nBucketCount;        // 0x00
    Node_14084BAD0** pBuckets;              // 0x08
};

// Destroys every node in every bucket, then frees the bucket array.
struct Table_14084BAD0;

// 0x0000000141335840
void sub_0000000141335840(Table_14084BAD0* pThisArg)
{
    Member_141335840* pThis = (Member_141335840*)pThisArg;
    if (!pThis->pBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
    {
        Node_14084BAD0* pNode = pThis->pBuckets[i];
        while (pNode)
        {
            Node_14084BAD0* pNext = pNode->pNext;
            sub_0000000141334470((Owner_141334470*)pNode->aValue);
            FreeMemory_14084BAD0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14084BAD0(pThis->pBuckets);
    pThis->pBuckets = nullptr;
}
