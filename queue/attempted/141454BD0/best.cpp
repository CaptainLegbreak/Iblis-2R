#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorSlots
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct Key_141454D20;
struct Node_141454D20;
unsigned long long sub_000000014146CDB0(const Key_141454D20* pKey);   // 0x000000014146CDB0
Node_141454D20** sub_0000000141455110(unsigned long long nBucket, Node_141454D20** ppBucket, const Key_141454D20* pKey);   // 0x0000000141455110

struct Key_141454BD0
{
    char a[0x80];

    Key_141454BD0(const Key_141454BD0& tOther);   // 0x00000001412B8C90
};
// The value: two pointers, empty at first.
struct Value_141454BD0
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08

    Value_141454BD0() : p00(nullptr), p08(nullptr) {}
};
struct Pair_141454BD0
{
    Key_141454BD0 tKey;                         // 0x00
    Value_141454BD0 tValue;                     // 0x80

    __forceinline void CopyFrom(const Key_141454BD0& t)
    {
        ::new (static_cast<void*>(&tKey)) Key_141454BD0(t);
        ::new (static_cast<void*>(&tValue)) Value_141454BD0();
    }
};
struct Node_141454BD0
{
    Node_141454BD0* pNext;                      // 0x00
    Pair_141454BD0 tPair;                       // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_141454BD0
{
    unsigned long long nBuckets;                // 0x00
    Node_141454BD0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    void sub_00000001414551E0(unsigned long long nRequested);   // 0x00000001414551E0
    Value_141454BD0& operator[](const Key_141454BD0& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x0000000141454BD0
Value_141454BD0& Map_141454BD0::operator[](const Key_141454BD0& tKey)
{
    if (!ppBuckets)
        sub_00000001414551E0(nBuckets);
    const Key_141454D20* const pKey = reinterpret_cast<const Key_141454D20*>(&tKey);
    Node_141454BD0** ppBucket = &ppBuckets[sub_000000014146CDB0(pKey) & (nBuckets - 1)];
    // The original does not set the first argument, the bucket's number, which the callee never reads.
    Node_141454BD0* pFound = *reinterpret_cast<Node_141454BD0**>(sub_0000000141455110(0, reinterpret_cast<Node_141454D20**>(ppBucket), pKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_141454BD0), 16);
        pFound = static_cast<Node_141454BD0*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_00000001414551E0(nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
