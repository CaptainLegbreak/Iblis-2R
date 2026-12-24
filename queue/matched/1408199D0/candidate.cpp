#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Hash_14054D2D0;
void sub_0000000140086A40(Hash_14054D2D0* pHash, unsigned long long nBuckets);   // 0x0000000140086A40

// The allocator's Alloc slot, read before the call.
typedef void* (*AllocFn_1408199D0)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);

struct Entry_140845A80;
struct Span_140845A80
{
    const Entry_140845A80* pData;   // 0x00
    unsigned long long nCount;      // 0x08
};
struct Array_140845A80
{
    Entry_140845A80* pData;         // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10

    Array_140845A80(const Span_140845A80& tFrom);   // 0x0000000140845A80
};

struct Node_1408199D0;

// The bucket's head, through an iterator that is moved on to it.
struct BucketIterator_1408199D0
{
    Node_1408199D0** ppNode;
};
__forceinline Node_1408199D0*& BucketAt(Node_1408199D0** ppBuckets, unsigned long long nIndex)
{
    BucketIterator_1408199D0 it;
    it.ppNode = ppBuckets;
    BucketIterator_1408199D0& r = it;
    r.ppNode += nIndex;
    return *r.ppNode;
}

// A node of this map: the key and a 16-byte value.
struct Node_1408199D0
{
    Node_1408199D0* pNext;          // 0x00
    unsigned int nKey;              // 0x08
    union
    {
        Span_140845A80 tSpan;       // 0x10: the value seen as a span, when it is copied
        Array_140845A80 tValue;     // 0x10
    };
};

// A blz hash map keyed by an unsigned int.
struct Map_1408199D0
{
    unsigned long long nBucketCount;    // 0x00
    Node_1408199D0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

// Copy-constructs the map from pOther: the same bucket count, size and load factor, then a copy of every node,
// each pushed on the front of its bucket's chain.
// 0x00000001408199D0
Map_1408199D0* sub_00000001408199D0(Map_1408199D0* pThis, const Map_1408199D0* pOther)
{
    const unsigned long long nBucketCount = pOther->nBucketCount;
    pThis->nBucketCount = nBucketCount;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140086A40(reinterpret_cast<Hash_14054D2D0*>(pThis), nBucketCount);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_1408199D0** ppBuckets = pThis->ppBuckets;
            for (const Node_1408199D0* pNode = BucketAt(pOther->ppBuckets, i); pNode; pNode = pNode->pNext)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                AllocFn_1408199D0 pfnAlloc = reinterpret_cast<AllocFn_1408199D0>((*reinterpret_cast<void***>(pAllocator))[1]);
                Node_1408199D0* pCopy = static_cast<Node_1408199D0*>(pfnAlloc(pAllocator, 0x28, 0x10));
                pCopy->pNext = BucketAt(ppBuckets, i);
                pCopy->nKey = pNode->nKey;
                new (&pCopy->tValue) Array_140845A80(pNode->tSpan);
                BucketAt(ppBuckets, i) = pCopy;
            }
        }
    }
    return pThis;
}
