struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_1414DF7F0
{
    unsigned long long nTagged;
    char aInline[0x20];
    __forceinline IPayload_14008F8C0* Get()
    {
        if (*reinterpret_cast<unsigned char*>(&nTagged) & 1)
            return reinterpret_cast<IPayload_14008F8C0*>(nTagged & ~1ull);
        return reinterpret_cast<IPayload_14008F8C0*>(this);
    }
    __forceinline ~Slot_1414DF7F0()
    {
        if (IPayload_14008F8C0* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct HashNode_1414DF7F0
{
    HashNode_1414DF7F0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    Slot_1414DF7F0 tValue;                  // 0x10
};

struct HashTable_1414DF7F0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1414DF7F0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1414DF7F0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// Removes the entry for *pKey from a blz chained hash table and frees its node; returns 1 if one was removed, else 0.
// 0x00000001414DF7F0
int sub_00000001414DF7F0(HashTable_1414DF7F0* pTable, const unsigned long long* pKey)
{
    if (!pTable->ppBuckets)
        return 0;
    unsigned long long nKey = *pKey;
    HashNode_1414DF7F0** ppLink = &pTable->ppBuckets[HashKey_1414DF7F0(nKey) & (pTable->nBucketCount - 1)];
    for (HashNode_1414DF7F0* pIter = *ppLink; pIter; pIter = pIter->pNext)
    {
        if (nKey == pIter->nKey)
            break;
        ppLink = &pIter->pNext;
    }
    HashNode_1414DF7F0* pNode = *ppLink;
    if (!pNode)
        return 0;
    HashNode_1414DF7F0* pNext = pNode->pNext;
    pNode->~HashNode_1414DF7F0();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --pTable->nSize;
    return 1;
}
