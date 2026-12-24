// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, empty record}, then grows past the load factor.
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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_000000014005D040() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[nSize] = 0; }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct Value_14075DE30
{
    String_000000014005D040 tFirst;         // 0x00
    String_000000014005D040 tSecond;        // 0x28
    String_000000014005D040 tThird;         // 0x50
    unsigned long long nUnk78 = 0;          // 0x78
    unsigned long long nUnk80 = 0;          // 0x80
    String_000000014005D040 tFourth;        // 0x88
    unsigned long long nUnkB0 = 0;          // 0xB0
};

struct Pair_14075DE30
{
    String_000000014005D040 tKey;           // 0x00
    Value_14075DE30 tValue;                 // 0x28

    __forceinline Pair_14075DE30(String_000000014005D040&& tKeyIn) : tKey((String_000000014005D040&&)tKeyIn), tValue() {}
};
struct Node_14075DE30
{
    Node_14075DE30* pNext;                  // 0x00
    Pair_14075DE30 tPair;                   // 0x08
};

struct Map_14075DE30
{
    unsigned long long nBucketCount;        // 0x00
    Node_14075DE30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14075DE30* Insert(Node_14075DE30** ppBucket, String_000000014005D040&& tKey);
    Value_14075DE30& operator[](String_000000014005D040&& tKey);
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
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
inline Node_14075DE30** FindLink(Node_14075DE30** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_14075DE30* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_14075DE30* Map_14075DE30::Insert(Node_14075DE30** ppBucket, String_000000014005D040&& tKey)
{
    Node_14075DE30* pNode = static_cast<Node_14075DE30*>(Allocate(sizeof(Node_14075DE30), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_14075DE30((String_000000014005D040&&)tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount * 2);
    return pNode;
}

// 0x000000014075DE30
Value_14075DE30& Map_14075DE30::operator[](String_000000014005D040&& tKey)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    Node_14075DE30** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_14075DE30** ppBucket = &pBuckets[sub_000000014005F960(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_14075DE30* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        return Insert(ppBucket, (String_000000014005D040&&)tKey)->tPair.tValue;
    return pFound->tPair.tValue;
}
