extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_1407BB4E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long volatile nRefs;                    // 0x0C
};

struct HashNode_1407BB4E0
{
    HashNode_1407BB4E0* pNext;              // 0x00
    unsigned int nKey;                      // 0x08
    char unk0C[0x18 - 0x0C];
    Shared_1407BB4E0* pValue;               // 0x18

    ~HashNode_1407BB4E0()
    {
        Shared_1407BB4E0* pShared = pValue;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct HashTable_1407BB4E0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1407BB4E0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

// Removes the entry for *pKey (hashed as itself) from a blz chained hash table, dropping its reference and freeing
// the node; returns 1 if one was removed, else 0.
// 0x00000001407BB4E0
int sub_00000001407BB4E0(HashTable_1407BB4E0* pTable, const unsigned int* pKey)
{
    if (!pTable->ppBuckets)
        return 0;
    HashNode_1407BB4E0** ppLink = &pTable->ppBuckets[(pTable->nBucketCount - 1) & *pKey];
    for (HashNode_1407BB4E0* pIter = *ppLink; pIter; pIter = pIter->pNext)
    {
        if (*pKey == pIter->nKey)
            break;
        ppLink = &pIter->pNext;
    }
    HashNode_1407BB4E0* pNode = *ppLink;
    if (!pNode)
        return 0;
    HashNode_1407BB4E0* pNext = pNode->pNext;
    pNode->~HashNode_1407BB4E0();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --pTable->nSize;
    return 1;
}
