#include "D2R/Allocator.h"

class IAllocator_1406577E0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// A value's bytes, on the heap.
struct Buffer_1406577E0
{
    void* pUnknown00;                       // 0x00
    void* pUnknown08;                       // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    __forceinline Buffer_1406577E0() : pUnknown00(nullptr), pUnknown08(nullptr), pData(nullptr), bDefault(true) {}
    __forceinline ~Buffer_1406577E0()
    {
        if (pData)
            reinterpret_cast<IAllocator_1406577E0*>(g_0000000141A87F18)->Free(pData);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

template <class T> struct W { T v; };
struct Node_140183680
{
    Node_140183680* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    Buffer_1406577E0* pValue;               // 0x10
};
struct Iterator_140183680
{
    Node_140183680* pNode;                          // 0x00
    Node_140183680** ppBucket;                      // 0x08
    Node_140183680** ppEnd;                         // 0x10

    __forceinline Iterator_140183680(Node_140183680* p, Node_140183680** pp) : pNode(p), ppBucket(pp) {}
};
struct InsertResult_140183680
{
    Node_140183680* pNode;                          // 0x00
    Node_140183680** ppBucket;                      // 0x08
    Node_140183680** ppEnd;                         // 0x10
    bool bInserted;                         // 0x18
};

__forceinline unsigned long long Hash_140183680(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1400F9010
{
    unsigned long long nBucketCount;        // 0x00
    Node_140183680** ppBuckets;                     // 0x08

    // noalias (non-original): link-time code generation knew that it keeps no pointer to its arguments.
    __declspec(noalias) InsertResult_140183680 sub_00000001400F9010(const unsigned long long& nKey, Buffer_1406577E0*&& pValue);   // 0x00000001400F9010

    __forceinline Iterator_140183680 End() { return Iterator_140183680(nullptr, ppBuckets + nBucketCount); }
    __forceinline Iterator_140183680 Find(const unsigned long long& nKey)
    {
        Node_140183680** const pp = ppBuckets;
        const unsigned long long nCount = nBucketCount;
        if (!pp)
            return Iterator_140183680(nullptr, pp + nCount);
        const unsigned long long nBucket = Hash_140183680(nKey) & (nCount - 1);
        Node_140183680** ppNode = &pp[nBucket];
        for (Node_140183680* pNode = *ppNode; pNode; pNode = *ppNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppNode = &pNode->pNext;
        }
        Node_140183680* pFound = *ppNode;
        return Iterator_140183680(pFound, pp + (pFound ? nBucket : nCount));
    }
    __forceinline Iterator_140183680 Find2(const unsigned long long& nKey)
    {
        W<Node_140183680**> pp = {ppBuckets};
        unsigned long long nCount = nBucketCount;
        if (!pp.v)
        {
            const unsigned long long& n = nCount;
            return Iterator_140183680(nullptr, pp.v + n);
        }
        unsigned long long nBucket = Hash_140183680(nKey) & (nCount - 1);
        W<Node_140183680**> ppNode = {&pp.v[nBucket]};
        for (W<Node_140183680*> pNode = {*ppNode.v}; pNode.v; pNode.v = *ppNode.v)
        {
            if (nKey == pNode.v->nKey)
                break;
            ppNode.v = &pNode.v->pNext;
        }
        Node_140183680* pFound = *ppNode.v;
        if (!pFound)
            nBucket = nCount;
        return Iterator_140183680(pFound, pp.v + nBucket);
    }
};

struct Slot_140183680
{
    Buffer_1406577E0* p;
};
// The value stored under the key, added when it is missing.
__forceinline Buffer_1406577E0* GetOrAdd_140183680(Map_1400F9010* pMap, W<unsigned long long> nKey, Slot_140183680& tNew)
{
    Iterator_140183680 tFound = pMap->Find(nKey.v);
    if (!tFound.pNode)
    {
        tNew.p = new Buffer_1406577E0;
        pMap->sub_00000001400F9010(nKey.v, static_cast<Buffer_1406577E0*&&>(tNew.p));
        delete tNew.p;
        tFound = pMap->Find2(nKey.v);
    }
    return tFound.pNode->pValue;
}

// Sets the value stored under a fixed key to 8 bytes from pSource, adding the entry when it is missing.
// The second parameter only lends its stack slot to the new value here; what callers pass in it is not read.
// 0x0000000140183680
void sub_0000000140183680(Map_1400F9010* pMap, Slot_140183680 tNew, const void* pSource)
{
    Buffer_1406577E0* pValue = GetOrAdd_140183680(pMap, W<unsigned long long>{0x825996A80BE4B12Eull}, tNew);
    pValue->bDefault = false;
    sub_00000001406577E0(pValue, pSource, 8);
}
