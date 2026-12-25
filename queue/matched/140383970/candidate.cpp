// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ShortHashTable_140387230;
void sub_0000000140387230(ShortHashTable_140387230* pMap, unsigned long long nRequested);   // 0x0000000140387230

struct Node_140383970
{
    Node_140383970* pNext;                  // 0x00
    short nKey;                             // 0x08
    int nValue;                             // 0x0C
};

struct Map_140383970
{
    unsigned long long nBucketCount;        // 0x00
    Node_140383970** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    int& operator[](const short& nKey);
};

static __forceinline unsigned long long HashKey_140383970(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline int& Map_140383970::operator[](const short& nKey)
{
    if (!ppBuckets)
        sub_0000000140387230((ShortHashTable_140387230*)this, nBucketCount);
    unsigned long long nHash = HashKey_140383970(nKey);
    Node_140383970** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140383970** ppSlot = ppBucket;
    for (Node_140383970* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_140383970* pNode = *ppSlot;
    if (!pNode)
    {
        pNode = (Node_140383970*)sub_0000000140B3AC60()->Allocate(sizeof(Node_140383970), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140387230((ShortHashTable_140387230*)this, nBucketCount * 2);
    }
    return pNode->nValue;
}

struct Game_140383970
{
    char unk0x00000[0x176F8];
    Map_140383970 tCounts;                  // 0x176F8
};

struct Record_140383970
{
    char unk0x00[4];
    short nId;                              // 0x04
};

// Adds to the count the game keeps for the record's id.
// 0x0000000140383970
void sub_0000000140383970(Game_140383970* pGame, const Record_140383970* pRecord, int nCount)
{
    if (nCount <= 0)
        return;
    const short nId = pRecord->nId;
    pGame->tCounts[nId] += nCount;
}
