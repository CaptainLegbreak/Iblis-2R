// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, zero value}, then grows past the load factor.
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

    String_140C2CFB0(const String_140CA9E50& tText) { sub_000000014005CDA0(this, tText.pData, tText.nSize); }
};

// Two 32-bit parts, cleared together; the second is then set to zero again.
struct Value_1413680A0
{
    union
    {
        unsigned long long nAll;            // 0x00
        int aParts[2];                      // 0x00
    };

    Value_1413680A0() : nAll(0) { aParts[1] = 0; }
};

struct Pair_1413680A0
{
    String_140C2CFB0 tKey;                  // 0x00
    Value_1413680A0 tValue;                // 0x28

    Pair_1413680A0(const String_140CA9E50& tKeyIn) : tKey(tKeyIn), tValue() {}
};
struct Node_1413680A0
{
    Node_1413680A0* pNext;                  // 0x00
    Pair_1413680A0 tPair;                   // 0x08
};

struct Map_1413680A0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413680A0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_1413680A0* Insert(Node_1413680A0** ppBucket, const String_140CA9E50& tKey);
    Value_1413680A0& operator[](const String_140CA9E50& tKey);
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
inline Node_1413680A0** FindLink(Node_1413680A0** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1413680A0* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_1413680A0* Map_1413680A0::Insert(Node_1413680A0** ppBucket, const String_140CA9E50& tKey)
{
    Node_1413680A0* pNode = static_cast<Node_1413680A0*>(Allocate(sizeof(Node_1413680A0), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_1413680A0(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}

// 0x00000001413680A0
Value_1413680A0& Map_1413680A0::operator[](const String_140CA9E50& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_1413680A0** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_1413680A0** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_1413680A0* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        return Insert(ppBucket, tKey)->tPair.tValue;
    return pFound->tPair.tValue;
}
