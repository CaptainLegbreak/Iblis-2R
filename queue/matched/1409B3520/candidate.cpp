#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1409B9CC0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1409B9CC0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
void sub_00000001409B9CC0(Array_1409B9CC0* pArray, void* const* pValue);   // 0x00000001409B9CC0

struct Source_1409B3520
{
    void* pUnused;                          // 0x00
    unsigned long long nKey;                // 0x08
};

struct Node_1409B3520
{
    Node_1409B3520* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Array_1409B9CC0 tValues;                // 0x10
};

struct Map_1409B3520
{
    unsigned long long nBucketCount;        // 0x00
    Node_1409B3520** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Array_1409B9CC0& operator[](const unsigned long long& nKey);
};
struct BlzIntHashTable;
void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0

static __forceinline unsigned long long HashKey_1409B3520(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Array_1409B9CC0& Map_1409B3520::operator[](const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001409AB7D0_Rehash((BlzIntHashTable*)this, nBucketCount);
    unsigned long long nHash = HashKey_1409B3520(nKey);
    Node_1409B3520** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_1409B3520** ppSlot = ppBucket;
    for (Node_1409B3520* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_1409B3520* pNode = *ppSlot;
    if (!pNode)
    {
        pNode = (Node_1409B3520*)sub_0000000140B3AC60()->Allocate(sizeof(Node_1409B3520), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        new (&pNode->tValues) Array_1409B9CC0();
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_00000001409AB7D0_Rehash((BlzIntHashTable*)this, nBucketCount * 2);
    }
    return pNode->tValues;
}

struct Index_1409B3520
{
    Map_1409B3520* pByKey;                  // 0x00
    Array_1409B9CC0* pAll;                  // 0x08

    void Add(Source_1409B3520* pSource, void* pValue);
};

// Adds a value to the list kept for its source's key (when it has a source) and to the list of all values.
// 0x00000001409B3520
void Index_1409B3520::Add(Source_1409B3520* pSource, void* pValue)
{
    if (pSource)
        sub_00000001409B9CC0(&(*pByKey)[pSource->nKey], &pValue);
    sub_00000001409B9CC0(pAll, &pValue);
}
