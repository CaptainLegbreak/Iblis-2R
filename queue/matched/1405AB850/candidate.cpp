// A string-keyed hash map's operator[]: allocates the buckets on first use, finds the key's link, and when missing
// inserts a node {next, key, false}, then grows past the load factor.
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

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_1405AB850
{
    Node_1405AB850* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
    bool bValue;                            // 0x18

    Node_1405AB850(Node_1405AB850* pNextIn, const String_140C2E2D0& tKeyIn) : pNext(pNextIn)
    {
        tKey.pData = tKeyIn.pData;
        tKey.nSize = tKeyIn.nSize;
        bValue = false;
    }
};

struct Map_1405AB850
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405AB850** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_1405AB850* Insert(Node_1405AB850** ppBucket, const String_140C2E2D0& tKey);
    bool& operator[](const String_140C2E2D0& tKey);
};

inline bool EqualText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return false;
    }
    return (int)nLeft == (int)nRight;
}

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
inline Node_1405AB850** FindLink(Node_1405AB850** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1405AB850* pNode = *ppBucket;
    while (pNode)
    {
        if (EqualText(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_1405AB850* Map_1405AB850::Insert(Node_1405AB850** ppBucket, const String_140C2E2D0& tKey)
{
    Node_1405AB850* pNode = static_cast<Node_1405AB850*>(Allocate(sizeof(Node_1405AB850), 16));
    *ppBucket = new (pNode) Node_1405AB850(*ppBucket, tKey);
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount * 2);
    return pNode;
}

// 0x00000001405AB850
bool& Map_1405AB850::operator[](const String_140C2E2D0& tKey)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    Node_1405AB850** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_1405AB850** ppBucket = &pBuckets[sub_000000014005F960(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_1405AB850* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        pFound = Insert(ppBucket, tKey);
    return pFound->bValue;
}
