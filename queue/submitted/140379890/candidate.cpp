struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IdentityHashNode_C9A10
{
    IdentityHashNode_C9A10* pNext;          // 0x00
    unsigned nKey;                          // 0x08
};
struct IdentityHashTable_C9A10
{
    unsigned long long nBucketCount;        // 0x00
    IdentityHashNode_C9A10** ppBuckets;     // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct Iterator_14037DBE0
{
    IdentityHashNode_C9A10* pNode;          // 0x00
    IdentityHashNode_C9A10** ppBucket;      // 0x08
    IdentityHashNode_C9A10** ppEnd;         // 0x10

    Iterator_14037DBE0(IdentityHashNode_C9A10* pN, IdentityHashNode_C9A10** ppB, IdentityHashNode_C9A10** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_14037DBE0
{
    Iterator_14037DBE0 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_14037DBE0(const Iterator_14037DBE0& it, bool b) : tIt(it), bInserted(b) {}
};
template <class Table, class Node> __forceinline void HashTable_Clear(Table* pTable)
{
    if (pTable->ppBuckets)
    {
        for (unsigned long long i = 0; i < pTable->nBucketCount; ++i)
        {
            Node* pNode = pTable->ppBuckets[i];
            while (pNode)
            {
                Node* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            pTable->ppBuckets[i] = nullptr;
        }
    }
    pTable->nSize = 0;
}
struct IdentityHashSet_14037DBE0 : IdentityHashTable_C9A10
{
    InsertResult_14037DBE0 sub_000000014037DBE0(const unsigned int& nKey);   // 0x000000014037DBE0
    __forceinline void Clear() { HashTable_Clear<IdentityHashTable_C9A10, IdentityHashNode_C9A10>(this); }
};

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                  // 0x00
    int nKey;                               // 0x08
    int nValue;                             // 0x0C
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40
__forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
__forceinline BlzIntHashNode** FindLink(BlzIntHashNode** ppLink, const int& nKey)
{
    while (BlzIntHashNode* pNode = *ppLink)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
struct IntHashSet_140379890 : BlzIntHashTable
{
    __forceinline void Clear() { HashTable_Clear<BlzIntHashTable, BlzIntHashNode>(this); }
    __forceinline void Reserve(unsigned long long nCount)
    {
        sub_0000000140086A40_Rehash(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f));
    }
    __forceinline void Insert(const int& nKey)
    {
        const unsigned long long nHash = HashKey(nKey);
        if (!ppBuckets)
            sub_0000000140086A40_Rehash(this, nBucketCount);
        BlzIntHashNode** ppLink = FindLink(&ppBuckets[nHash & (nBucketCount - 1)], nKey);
        if (*ppLink)
            return;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        BlzIntHashNode* pNode = static_cast<BlzIntHashNode*>(pfnAllocate(pAllocator, 0x10, 0x10));
        pNode->pNext = nullptr;
        pNode->nKey = nKey;
        *ppLink = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_0000000140086A40_Rehash(this, nBucketCount * 2);
    }
};

struct Entry_1402EECC0
{
    int nSlot;                              // 0x00: the level
    int nUnk04;                             // 0x04
    unsigned int nUnk08;                    // 0x08
    unsigned char nUnk0C;                   // 0x0C
};
struct Entry_140379890
{
    char unk0x000[8];
    unsigned int nUnk08;                    // 0x008
    char unk0x00C[0x710 - 0xC];
};
template <class T> struct List_140379890
{
    T* pData;                               // 0x00
    unsigned long long nCount;              // 0x08

    __forceinline T* begin() const { return pData; }
    __forceinline T* end() const { return pData + nCount; }
};
struct Owner_1402EECC0
{
    char unk0x0000[0x5820];
    List_140379890<Entry_1402EECC0> tEntries;   // 0x5820
    char unk0x5830[0x5BA8 - 0x5830];
    List_140379890<Entry_140379890> tOthers;    // 0x5BA8
};

// Collects the levels on the game's list, and the values that go with them and with the entries of its other list.
// 0x0000000140379890
void sub_0000000140379890(const Owner_1402EECC0* pGame, IdentityHashSet_14037DBE0* pValues, IntHashSet_140379890* pLevels)
{
    pValues->Clear();
    pLevels->Clear();
    pLevels->Reserve(pGame->tEntries.nCount);
    for (const Entry_1402EECC0& tEntry : pGame->tEntries)
    {
        pValues->sub_000000014037DBE0(tEntry.nUnk08);
        pLevels->Insert(tEntry.nSlot);
    }
    for (const Entry_140379890& tEntry : pGame->tOthers)
        pValues->sub_000000014037DBE0(tEntry.nUnk08);
}
