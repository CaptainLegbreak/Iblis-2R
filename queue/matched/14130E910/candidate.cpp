// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, empty vector}, then grows past the load factor.
#include <cstring>
#include <new>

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

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_140C2CFB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Inner_14130E910
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct Pair_14130E910
{
    String_140C2CFB0 tKey;                  // 0x00
    Inner_14130E910 tValue;                // 0x28

    Pair_14130E910(const String_140CA9E50& tKeyIn)
    {
        sub_000000014005CDA0(&tKey, tKeyIn.pData, tKeyIn.nSize);
        tValue.nBucketCount = 8;
        tValue.nSize = 0;
        tValue.ppBuckets = 0;
        tValue.fMaxLoadFactor = 1.0f;
    }
};
struct Node_14130E910
{
    Node_14130E910* pNext;                  // 0x00
    Pair_14130E910 tPair;                   // 0x08
};

struct Map_14130E910
{
    unsigned long long nBucketCount;        // 0x00
    Node_14130E910** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14130E910* Insert(Node_14130E910** ppBucket, const String_140CA9E50& tKey);
    Inner_14130E910& operator[](const String_140CA9E50& tKey);
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
inline Node_14130E910** FindLink(Node_14130E910** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_14130E910* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_14130E910* Map_14130E910::Insert(Node_14130E910** ppBucket, const String_140CA9E50& tKey)
{
    Node_14130E910* pNode = static_cast<Node_14130E910*>(Allocate(sizeof(Node_14130E910), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_14130E910(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}

// 0x000000014130E910
Inner_14130E910& Map_14130E910::operator[](const String_140CA9E50& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_14130E910** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_14130E910** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_14130E910* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        return Insert(ppBucket, tKey)->tPair.tValue;
    return pFound->tPair.tValue;
}
