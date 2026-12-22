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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

// A string with a 0x40-byte inline buffer.
struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    String_140237810(const String_140237810& __restrict t);   // 0x0000000140237810
};

struct Entry_140237E30
{
    String_140237810 tKey;                  // 0x00
    void* pValue;                           // 0x58

    Entry_140237E30(const Entry_140237E30& t) : tKey(t.tKey), pValue(t.pValue) {}
};

struct Node_140237E30
{
    Node_140237E30* pNext;                  // 0x00
    Entry_140237E30 tEntry;                 // 0x08

    Node_140237E30(const Entry_140237E30& t) : pNext(nullptr), tEntry(t) {}
};

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Iterator_140237E30
{
    Node_140237E30* pNode;                  // 0x00
    Node_140237E30** ppBucket;              // 0x08
    Node_140237E30** ppEnd;                 // 0x10

    Iterator_140237E30(Node_140237E30* p, Node_140237E30** pp, Node_140237E30** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

struct InsertResult_140237E30
{
    Iterator_140237E30 tWhere;              // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140237E30(const Iterator_140237E30& t, bool b) : tWhere(t), bInserted(b) {}
};

struct Map_140237E30
{
    unsigned long long nBuckets;            // 0x00
    Node_140237E30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    bool GrowIfNeeded()
    {
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoadFactor)
        {
            sub_0000000140086D30((Hash_1405BBDA0*)this, nBuckets * 2);
            return true;
        }
        return false;
    }
    Iterator_140237E30 LinkNode(unsigned long long nHash, Node_140237E30** ppBucket, Node_140237E30** ppLink, Node_140237E30* pNode)
    {
    *ppLink = pNode;
    ++nSize;
    if (GrowIfNeeded())
        ppBucket = &ppBuckets[nHash & (nBuckets - 1)];
    return Iterator_140237E30(pNode, ppBucket, ppBuckets + nBuckets);
    }
    InsertResult_140237E30 Insert(const Entry_140237E30& tEntry);
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

// Walks a bucket's chain to the link that points at the node with the key, or to the chain's last link
// (0x0000000140069FB0, inlined).
inline Node_140237E30** FindLink_140237E30(Node_140237E30** ppBucket, const String_140237810* pKey)
{
    Node_140237E30* pNode = *ppBucket;
    if (pNode)
    {
        unsigned long long nSize = pKey->nSize;
        const char* pData = pKey->pData;
        do
        {
            if (CompareText(pData, nSize, pNode->tEntry.tKey.pData, pNode->tEntry.tKey.nSize) == 0)
                break;
            ppBucket = &pNode->pNext;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return ppBucket;
}

__forceinline Node_140237E30* CreateNode_140237E30(const Entry_140237E30& tEntry)
{
    DamageAllocator* pAllocator = (DamageAllocator*)sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140237E30* pNode = (Node_140237E30*)pfAlloc(pAllocator, sizeof(Node_140237E30), 16);
    return new (pNode) Node_140237E30(tEntry);
    return pNode;
}

// Adds a copy of an entry unless its key is there; reports its node, bucket, the end of the buckets and whether it was added.
// 0x0000000140237E30
InsertResult_140237E30 Map_140237E30::Insert(const Entry_140237E30& tEntry)
{
    unsigned long long nHash = sub_0000000140064860(tEntry.tKey.pData, tEntry.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140086D30((Hash_1405BBDA0*)this, nBuckets);
    Node_140237E30** ppBucket = &ppBuckets[nHash & (nBuckets - 1)];
    Node_140237E30** ppLink = FindLink_140237E30(ppBucket, &tEntry.tKey);
    if (*ppLink)
    {
        return InsertResult_140237E30(Iterator_140237E30(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    }
    Node_140237E30* pNode = CreateNode_140237E30(tEntry);
    return InsertResult_140237E30(LinkNode(nHash, ppBucket, ppLink, pNode), true);
}
