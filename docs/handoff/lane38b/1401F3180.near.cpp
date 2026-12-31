#include <string.h>
#include <new>

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
#define KEY(p) (p)

// A string with a 0x40-byte inline buffer.
struct String_1401F2B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    String_1401F2B60(const String_1401F2B60& __restrict t);   // 0x00000001401F2B60
};

struct Entry_1401F3180
{
    String_1401F2B60 tKey;                  // 0x00
    void* pValue;                           // 0x58

    Entry_1401F3180(const Entry_1401F3180& t) : tKey(t.tKey), pValue(t.pValue) {}
};

struct Node_1401F3180
{
    Node_1401F3180* pNext;                  // 0x00
    Entry_1401F3180 tEntry;                 // 0x08

    Node_1401F3180(const Entry_1401F3180& t) : pNext(nullptr), tEntry(t) {}
};

struct Hash_14054D2D0;
void sub_0000000140077F70(Hash_14054D2D0* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct Iterator_1401F3180
{
    Node_1401F3180* pNode;                  // 0x00
    Node_1401F3180** ppBucket;              // 0x08
    Node_1401F3180** ppEnd;                 // 0x10

    Iterator_1401F3180(Node_1401F3180* p, Node_1401F3180** pp, Node_1401F3180** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

struct InsertResult_1401F3180
{
    Iterator_1401F3180 tWhere;              // 0x00
    bool bInserted;                         // 0x18

    InsertResult_1401F3180(const Iterator_1401F3180& t, bool b) : tWhere(t), bInserted(b) {}
};

struct Map_1401F3180
{
    unsigned long long nBuckets;            // 0x00
    Node_1401F3180** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    bool GrowIfNeeded()
    {
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoadFactor)
        {
            sub_0000000140077F70((Hash_14054D2D0*)this, nBuckets * 2);
            return true;
        }
        return false;
    }
    Iterator_1401F3180 LinkNode(unsigned long long nHash, Node_1401F3180** ppBucket, Node_1401F3180** ppLink, Node_1401F3180* pNode)
    {
    *ppLink = pNode;
    ++nSize;
    if (GrowIfNeeded())
        ppBucket = &ppBuckets[nHash & (nBuckets - 1)];
    return Iterator_1401F3180(pNode, ppBucket, ppBuckets + nBuckets);
    }
    InsertResult_1401F3180 Insert(const Entry_1401F3180& tEntry);
};

template <class T> __forceinline T Least(const T& a, const T& b) { return b < a ? b : a; } 
__forceinline int CompareText(const char* pLeft, const unsigned long long& nLeft, const char* pRight, const unsigned long long& nRight)
{
    const unsigned long long nCompare = Least(nLeft, nRight);
    int nResult = 0;
    if (nCompare)
        nResult = memcmp(pLeft, pRight, nCompare);
    if (nResult)
        return nResult;
    return (int)(nLeft - nRight);
}
__forceinline bool Same(const char* const& pLeft, const unsigned long long& nLeft, const char* const& pRight, const unsigned long long& nRight)
{
    return !CompareText(pLeft, nLeft, pRight, nRight);
}
__forceinline Node_1401F3180** FindLink_1401F3180(Node_1401F3180** ppBucket, const String_1401F2B60* pKey)
{
    Node_1401F3180* pNode = *ppBucket;
    while (pNode)
    {
        if (Same(pKey->pData, pKey->nSize, pNode->tEntry.tKey.pData, pNode->tEntry.tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_1401F3180* CreateNode_1401F3180(const Entry_1401F3180& tEntry)
{
    DamageAllocator* pAllocator = (DamageAllocator*)sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_1401F3180* pNode = (Node_1401F3180*)pfAlloc(pAllocator, sizeof(Node_1401F3180), 16);
    return new (pNode) Node_1401F3180(tEntry);
    return pNode;
}

// Adds a copy of an entry unless its key is there; reports its node, bucket, the end of the buckets and whether it was added.
// 0x00000001401F3180
InsertResult_1401F3180 Map_1401F3180::Insert(const Entry_1401F3180& tEntry)
{
    unsigned long long nHash = sub_000000014005F960(KEY(tEntry.tKey.pData), tEntry.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140077F70((Hash_14054D2D0*)this, nBuckets);
    Node_1401F3180** ppBucket = &ppBuckets[nHash & (nBuckets - 1)];
    Node_1401F3180** ppLink = FindLink_1401F3180(ppBucket, &tEntry.tKey);
    if (*ppLink)
    {
        return InsertResult_1401F3180(Iterator_1401F3180(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    }
    Node_1401F3180* pNode = CreateNode_1401F3180(tEntry);
    return InsertResult_1401F3180(LinkNode(nHash, ppBucket, ppLink, pNode), true);
}
