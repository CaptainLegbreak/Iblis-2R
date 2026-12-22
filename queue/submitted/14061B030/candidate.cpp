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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_14061B030
{
    Node_14061B030* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
    bool bValue;                            // 0x18

    Node_14061B030(Node_14061B030* pNextIn, const String_140CA9E50& tKeyIn) : pNext(pNextIn)
    {
        tKey.pData = tKeyIn.pData;
        tKey.nSize = tKeyIn.nSize;
        bValue = false;
    }
};

struct Map_14061B030
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061B030** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14061B030* Insert(Node_14061B030** ppBucket, const String_140CA9E50& tKey);
    bool& operator[](const String_140CA9E50& tKey);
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
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
inline Node_14061B030** FindLink(Node_14061B030** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_14061B030* pNode = *ppBucket;
    while (pNode)
    {
        if (EqualText(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_14061B030* Map_14061B030::Insert(Node_14061B030** ppBucket, const String_140CA9E50& tKey)
{
    Node_14061B030* pNode = static_cast<Node_14061B030*>(Allocate(sizeof(Node_14061B030), 16));
    *ppBucket = new (pNode) Node_14061B030(*ppBucket, tKey);
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}

// 0x000000014061B030
bool& Map_14061B030::operator[](const String_140CA9E50& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_14061B030** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_14061B030** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_14061B030* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        pFound = Insert(ppBucket, tKey);
    return pFound->bValue;
}
