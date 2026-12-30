// blz chained hash map from a byte to an array: emplace(key, value). The node is built first; if the
// key is already there, the new node and the array it copied are destroyed again. Returns {iterator, inserted}.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_140698C60
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

template <class T>
inline T* CopyTo(const T* pFirst, const T* pLast, T* pTo)
{
    // Non-original: a loop that leaves no code; it settles that the copy counts one pointer and a difference.
    for (int nOnce = 1; nOnce; --nOnce) {}

    T* pOut = pTo;
    for (const T* p = pFirst; p != pLast; ++p)
    {
        T* pAt = pOut;
        *pAt = *p;
        ++pOut;
    }
    return pTo;
}
// A blz array of ints; a negative capacity means that the buffer isn't its own.
struct IntArray_140698C60
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline void Append(const int* pBegin, const int* pEnd)
    {
        const unsigned long long nCount = pEnd - pBegin;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<VTable_140698C60**>(pAllocator))->Allocate;
        int* pTo = (int*)pfnAllocate(pAllocator, nCount * sizeof(int), 16);
        pData = pTo;
        nCapacity = nCount & 0x7fffffffffffffffull;
        CopyTo(pBegin, pEnd, pTo);
        nSize = nCount;
    }
    __forceinline IntArray_140698C60(const IntArray_140698C60& tOther) : pData(nullptr), nSize(0), nCapacity(0) { Append(tOther.pData, tOther.pData + tOther.nSize); }
    __forceinline ~IntArray_140698C60()
    {
        if ((long long)nCapacity >= 0)
        {
            int* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
// What a node holds: a key and its array.
struct Pair_140698C60
{
    unsigned char nKey;                          // 0x00
    IntArray_140698C60 tValue;                     // 0x08

    Pair_140698C60(const unsigned char& n, const IntArray_140698C60& t) : nKey(n), tValue(t) {}
};

struct Node_140698C60
{
    Node_140698C60* pNext;                      // 0x00
    unsigned char nKey;                                   // 0x08
    IntArray_140698C60 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140698C60** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct ByteHashTable_97460;
void sub_0000000140086E10_Rehash(ByteHashTable_97460* pTable, unsigned long long nBucketCount);   // 0x0000000140086E10

inline unsigned long long Hash(const unsigned char& key)
{
    unsigned long long x = key;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140698C60** FindLink(Node_140698C60** link, unsigned char key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iterator_140698C60
{
    Node_140698C60* pNode;                      // 0x00
    Node_140698C60** ppBucket;                  // 0x08
    Node_140698C60** ppEnd;                     // 0x10

    Iterator_140698C60(Node_140698C60* node, Node_140698C60** bucket, Node_140698C60** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140698C60
{
    Iterator_140698C60 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140698C60(const Iterator_140698C60& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140698C60 : BlzIntHashTable
{
    InsertResult_140698C60 Emplace(const unsigned char& key, const IntArray_140698C60& value);
};

// 0x0000000140698C60
InsertResult_140698C60 IntObjectMap_140698C60::Emplace(const unsigned char& key, const IntArray_140698C60& value)
{
    if (!ppBuckets)
        sub_0000000140086E10_Rehash((ByteHashTable_97460*)this, nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_140698C60**>(allocator))->Allocate;
    auto node = static_cast<Node_140698C60*>(allocate(allocator, sizeof(Node_140698C60), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_140698C60(key, value);
    const unsigned char& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~IntArray_140698C60();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140698C60(Iterator_140698C60(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140086E10_Rehash((ByteHashTable_97460*)this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140698C60(Iterator_140698C60(node, bucket, ppBuckets + nBucketCount), true);
}
