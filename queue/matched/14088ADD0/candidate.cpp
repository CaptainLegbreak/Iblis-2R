#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Hash_1405BBDA0;
void sub_0000000140097090(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140097090

// The allocator's Alloc slot, read before the call.
typedef void* (*AllocFn_14088ADD0)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);

struct Entry_1408B6F00;
struct Span_1408B6F00
{
    const Entry_1408B6F00* pData;   // 0x00
    unsigned long long nCount;      // 0x08
};
struct Array_1408B6F00
{
    Entry_1408B6F00* pData;         // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10

    Array_1408B6F00(const Span_1408B6F00& tFrom);   // 0x00000001408B6F00
};

struct Node_14088ADD0;

// The bucket's head, through an iterator that is moved on to it.
struct BucketIterator_14088ADD0
{
    Node_14088ADD0** ppNode;
};
__forceinline Node_14088ADD0*& BucketAt(Node_14088ADD0** ppBuckets, unsigned long long nIndex)
{
    BucketIterator_14088ADD0 it;
    it.ppNode = ppBuckets;
    BucketIterator_14088ADD0& r = it;
    r.ppNode += nIndex;
    return *r.ppNode;
}

// A node of this map: the key and a 16-byte value.
struct Node_14088ADD0
{
    Node_14088ADD0* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    union
    {
        Span_1408B6F00 tSpan;       // 0x10: the value seen as a span, when it is copied
        Array_1408B6F00 tValue;     // 0x10
    };
};

// A blz hash map keyed by an unsigned int.
struct Map_14088ADD0
{
    unsigned long long nBucketCount;    // 0x00
    Node_14088ADD0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

// Copy-constructs the map from pOther: the same bucket count, size and load factor, then a copy of every node,
// each pushed on the front of its bucket's chain.
// 0x000000014088ADD0
Map_14088ADD0* sub_000000014088ADD0(Map_14088ADD0* pThis, const Map_14088ADD0* pOther)
{
    const unsigned long long nBucketCount = pOther->nBucketCount;
    pThis->nBucketCount = nBucketCount;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140097090(reinterpret_cast<Hash_1405BBDA0*>(pThis), nBucketCount);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_14088ADD0** ppBuckets = pThis->ppBuckets;
            for (const Node_14088ADD0* pNode = BucketAt(pOther->ppBuckets, i); pNode; pNode = pNode->pNext)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                AllocFn_14088ADD0 pfnAlloc = reinterpret_cast<AllocFn_14088ADD0>((*reinterpret_cast<void***>(pAllocator))[1]);
                Node_14088ADD0* pCopy = static_cast<Node_14088ADD0*>(pfnAlloc(pAllocator, 0x28, 0x10));
                pCopy->pNext = BucketAt(ppBuckets, i);
                pCopy->nKey = pNode->nKey;
                new (&pCopy->tValue) Array_1408B6F00(pNode->tSpan);
                BucketAt(ppBuckets, i) = pCopy;
            }
        }
    }
    return pThis;
}
