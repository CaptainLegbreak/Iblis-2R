#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140A2C8D0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_140A2C8D0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
void sub_0000000140A2C8D0(Array_140A2C8D0* pArray, void* const* pValue);   // 0x0000000140A2C8D0

struct Source_140A26130
{
    void* pUnused;                          // 0x00
    unsigned long long nKey;                // 0x08
};

struct Node_140A26130
{
    Node_140A26130* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Array_140A2C8D0 tValues;                // 0x10
};

struct Map_140A26130
{
    unsigned long long nBucketCount;        // 0x00
    Node_140A26130** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Array_140A2C8D0& operator[](const unsigned long long& nKey);
};
struct BlzIntHashTable;
void sub_0000000140A1E3E0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0

static __forceinline unsigned long long HashKey_140A26130(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Array_140A2C8D0& Map_140A26130::operator[](const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_0000000140A1E3E0_Rehash((BlzIntHashTable*)this, nBucketCount);
    unsigned long long nHash = HashKey_140A26130(nKey);
    Node_140A26130** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140A26130** ppSlot = ppBucket;
    for (Node_140A26130* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_140A26130* pNode = *ppSlot;
    if (!pNode)
    {
        pNode = (Node_140A26130*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_140A26130), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        new (&pNode->tValues) Array_140A2C8D0();
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140A1E3E0_Rehash((BlzIntHashTable*)this, nBucketCount * 2);
    }
    return pNode->tValues;
}

struct Index_140A26130
{
    Map_140A26130* pByKey;                  // 0x00
    Array_140A2C8D0* pAll;                  // 0x08

    void Add(Source_140A26130* pSource, void* pValue);
};

// Adds a value to the list kept for its source's key (when it has a source) and to the list of all values.
// 0x0000000140A26130
void Index_140A26130::Add(Source_140A26130* pSource, void* pValue)
{
    if (pSource)
        sub_0000000140A2C8D0(&(*pByKey)[pSource->nKey], &pValue);
    sub_0000000140A2C8D0(pAll, &pValue);
}
