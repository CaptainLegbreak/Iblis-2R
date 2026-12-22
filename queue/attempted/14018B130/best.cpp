// String-keyed hash map emplace for an int value: builds the node first (key copied into an owned string), looks
// for an equal key in its bucket, and either frees the new node and returns the existing one, or links the new node
// at the end of the chain, grows past the load factor and returns it with the inserted flag set.

#include <cstring>


typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;

inline uint64_t ROTL64(uint64_t x, int r)
{
    return (x << r) | (x >> (64 - r));
}

inline uint64_t fmix64(uint64_t k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}


struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

// A copy of the verified string hash (and its tail mixer) so the compiler knows it writes no memory, as LTCG did.
static __forceinline void sub_0000000140BC7490(uint64_t* h1, uint64_t* h2, const uint8_t* tail, uint64_t len)
{
    const uint64_t c1 = 0x87c37b91114253d5ull;
    const uint64_t c2 = 0x4cf5ad432745937full;

    uint64_t k1 = 0;
    uint64_t k2 = 0;

    switch (len & 15)
    {
    case 15: k2 ^= ((uint64_t)tail[14]) << 48;
    case 14: k2 ^= ((uint64_t)tail[13]) << 40;
    case 13: k2 ^= ((uint64_t)tail[12]) << 32;
    case 12: k2 ^= ((uint64_t)tail[11]) << 24;
    case 11: k2 ^= ((uint64_t)tail[10]) << 16;
    case 10: k2 ^= ((uint64_t)tail[ 9]) << 8;
    case  9: k2 ^= ((uint64_t)tail[ 8]) << 0;
             k2 *= c2; k2 = ROTL64(k2, 33); k2 *= c1; *h2 ^= k2;

    case  8: k1 ^= ((uint64_t)tail[ 7]) << 56;
    case  7: k1 ^= ((uint64_t)tail[ 6]) << 48;
    case  6: k1 ^= ((uint64_t)tail[ 5]) << 40;
    case  5: k1 ^= ((uint64_t)tail[ 4]) << 32;
    case  4: k1 ^= ((uint64_t)tail[ 3]) << 24;
    case  3: k1 ^= ((uint64_t)tail[ 2]) << 16;
    case  2: k1 ^= ((uint64_t)tail[ 1]) << 8;
    case  1: k1 ^= ((uint64_t)tail[ 0]) << 0;
             k1 *= c1; k1 = ROTL64(k1, 31); k1 *= c2; *h1 ^= k1;
    };
}

static __declspec(noinline) uint64_t sub_0000000140064860(const void* key, uint64_t len)
{
    const uint8_t* data = (const uint8_t*)key;
    const uint64_t nblocks = len / 16;

    uint64_t h1 = 0;
    uint64_t h2 = 0;

    const uint64_t c1 = 0x87c37b91114253d5ull;
    const uint64_t c2 = 0x4cf5ad432745937full;

    const uint64_t* blocks = (const uint64_t*)(data);

    for (uint64_t i = 0; i < nblocks; i++)
    {
        uint64_t k1 = blocks[i * 2 + 0];
        uint64_t k2 = blocks[i * 2 + 1];

        k1 *= c1; k1 = ROTL64(k1, 31); k1 *= c2; h1 ^= k1;

        h1 = ROTL64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52dce729;

        k2 *= c2; k2 = ROTL64(k2, 33); k2 *= c1; h2 ^= k2;

        h2 = ROTL64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495ab5;
    }

    sub_0000000140BC7490(&h1, &h2, data + nblocks * 16, len);

    uint64_t b = h2 ^ len, a = h1 ^ len;
    a = a + b;
    b = a + b;
    a = fmix64(a);
    b = fmix64(b);
    h1 = a + b;
    return h1;
}

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Hash_1405BBDA0;
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120

struct StringView_14018B130
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_14018B130
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};

struct Node_14018B130
{
    Node_14018B130* pNext;                  // 0x00
    String_14018B130 tKey;                  // 0x08
    int nValue;                             // 0x30
};

struct Map_14018B130
{
    unsigned long long nBucketCount;        // 0x00
    Node_14018B130** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct EmplaceResult_14018B130
{
    Node_14018B130* pNode;                  // 0x00
    Node_14018B130** ppBucket;              // 0x08
    Node_14018B130** ppBucketsEnd;          // 0x10
    bool bInserted;                         // 0x18
};

inline int CompareKey(const String_14018B130& tLeft, const String_14018B130& tRight)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    if (nCount)
    {
        int nResult = memcmp(tLeft.pData, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)tLeft.nSize - (int)tRight.nSize;
}

inline void FreeMemory(void* pMemory)
{
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVTable->pfFree(pAllocator, pMemory);
}

// 0x000000014018B130
EmplaceResult_14018B130* sub_000000014018B130(Map_14018B130* pMap, EmplaceResult_14018B130* pResult, const StringView_14018B130* pKey, const int* pValue)
{
    if (!pMap->ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_14018B130* pNode = static_cast<Node_14018B130*>(pfAlloc(pAllocator, sizeof(Node_14018B130), 16));
    pNode->pNext = 0;
    sub_000000014005CDA0(&pNode->tKey, pKey->pData, pKey->nSize);
    pNode->nValue = *pValue;

    const unsigned long long nKeySize = pNode->tKey.nSize;
    Node_14018B130** ppBucket = &pMap->ppBuckets[sub_0000000140064860(pNode->tKey.pData, nKeySize) & (pMap->nBucketCount - 1)];
    Node_14018B130** ppLink = ppBucket;
    for (Node_14018B130* pEntry = *ppLink; pEntry; pEntry = pEntry->pNext)
    {
        const int nCompare = CompareKey(pNode->tKey, pEntry->tKey);
        if (!nCompare)
            break;
        ppLink = &pEntry->pNext;
    }

    Node_14018B130* pFound = *ppLink;
    if (pFound)
    {
        if (pNode->tKey.nCapacity >= 0)
            FreeMemory(pNode->tKey.pData);
        FreeMemory(pNode);
        pResult->pNode = pFound;
        pResult->ppBucket = ppBucket;
        pResult->ppBucketsEnd = &pMap->ppBuckets[pMap->nBucketCount];
        pResult->bInserted = false;
        return pResult;
    }

    pNode->pNext = 0;
    *ppLink = pNode;
    ++pMap->nSize;
    const bool bGrew = sub_0000000140086120(reinterpret_cast<Hash_1405BBDA0*>(pMap));
    const unsigned long long nBucketCount = pMap->nBucketCount;
    Node_14018B130** ppBuckets = pMap->ppBuckets;
    if (bGrew)
        ppBucket = &ppBuckets[sub_0000000140064860(pNode->tKey.pData, pNode->tKey.nSize) & (nBucketCount - 1)];
    pResult->pNode = pNode;
    pResult->ppBucket = ppBucket;
    pResult->ppBucketsEnd = &ppBuckets[nBucketCount];
    pResult->bInserted = true;
    return pResult;
}
