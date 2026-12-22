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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_000000014005D060() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[nSize] = 0; }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct Value_1407CED70
{
    String_000000014005D060 tFirst;         // 0x00
    String_000000014005D060 tSecond;        // 0x28
    String_000000014005D060 tThird;         // 0x50
    unsigned long long nUnk78 = 0;          // 0x78
    unsigned long long nUnk80 = 0;          // 0x80
    String_000000014005D060 tFourth;        // 0x88
    unsigned long long nUnkB0 = 0;          // 0xB0
};

struct Pair_1407CED70
{
    String_000000014005D060 tKey;           // 0x00
    Value_1407CED70 tValue;                 // 0x28

    __forceinline Pair_1407CED70(String_000000014005D060&& tKeyIn) : tKey((String_000000014005D060&&)tKeyIn), tValue() {}
};
struct Node_1407CED70
{
    Node_1407CED70* pNext;                  // 0x00
    Pair_1407CED70 tPair;                   // 0x08
};

struct Map_1407CED70
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407CED70** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_1407CED70* Insert(Node_1407CED70** ppBucket, String_000000014005D060&& tKey);
    Value_1407CED70& operator[](String_000000014005D060&& tKey);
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
inline Node_1407CED70** FindLink(Node_1407CED70** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1407CED70* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_1407CED70* Map_1407CED70::Insert(Node_1407CED70** ppBucket, String_000000014005D060&& tKey)
{
    Node_1407CED70* pNode = static_cast<Node_1407CED70*>(Allocate(sizeof(Node_1407CED70), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_1407CED70((String_000000014005D060&&)tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}

// 0x00000001407CED70
Value_1407CED70& Map_1407CED70::operator[](String_000000014005D060&& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_1407CED70** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_1407CED70** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_1407CED70* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        return Insert(ppBucket, (String_000000014005D060&&)tKey)->tPair.tValue;
    return pFound->tPair.tValue;
}
