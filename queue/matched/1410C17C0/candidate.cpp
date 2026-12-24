#include <new>
#include <string.h>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_1410C17C0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct HashTable_1410B0F00;
void sub_00000001410B0F00(HashTable_1410B0F00* pMap, unsigned long long nRequested);   // 0x00000001410B0F00

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
#pragma pack(push, 4)
// A generated message, seen through its fields: the copy constructor clears them and merges the source in.
struct Message_00000001410F1350
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    void* p14;                                  // 0x14  two fields cleared together
    int n1C;                                    // 0x1C

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350

    Message_00000001410F1350(const Message_00000001410F1350& from)
    {
        pVtbl = g_00000001416DE3E8;
        p08 = nullptr;
        p14 = nullptr;
        memset(&n10, 0, sizeof(n10));
        MergeFrom(from);
    }
    unsigned int GetId() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18); }
};
#pragma pack(pop)
inline unsigned long long Mix_1410C17C0(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline void Combine_1410C17C0(unsigned long long& nSeed, unsigned int n)
{
    nSeed ^= Mix_1410C17C0(n) + 0x9e3779b9u + (nSeed << 6) + (nSeed >> 2);
}

inline unsigned long long Hash_1410C17C0(const Message_00000001410F1350& tKey)
{
    unsigned long long nSeed = 0;
    Combine_1410C17C0(nSeed, tKey.GetId());
    return nSeed;
}

struct Node_1410C17C0;
inline Node_1410C17C0** FindLink_1410C17C0(Node_1410C17C0** ppLink, const Message_00000001410F1350& tKey);

// The value: two pointers and a count, all empty at first.
struct Value_1410C17C0
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10

    Value_1410C17C0() : p00(nullptr), p08(nullptr), n10(0) {}
};

struct Pair_1410C17C0
{
    alignas(8) Message_00000001410F1350 tKey;
    Value_1410C17C0 tValue;

    __forceinline void CopyFrom(const Message_00000001410F1350& t)
    {
        ::new (static_cast<void*>(&tKey)) Message_00000001410F1350(t);
        ::new (static_cast<void*>(&tValue)) Value_1410C17C0();
    }
};
struct Node_1410C17C0
{
    Node_1410C17C0* pNext;                             // 0x00
    Pair_1410C17C0 tPair;                              // 0x08
};

inline Node_1410C17C0** FindLink_1410C17C0(Node_1410C17C0** ppLink, const Message_00000001410F1350& tKey)
{
    Node_1410C17C0* pNode = *ppLink;
    while (pNode)
    {
        if (tKey.GetId() == pNode->tPair.tKey.GetId())
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

// A chained hash map with a power-of-two bucket count.
struct Map_1410C17C0
{
    unsigned long long nBuckets;                // 0x00
    Node_1410C17C0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_1410C17C0& operator[](const Message_00000001410F1350& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x00000001410C17C0
Value_1410C17C0& Map_1410C17C0::operator[](const Message_00000001410F1350& tKey)
{
    Node_1410C17C0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_00000001410B0F00(reinterpret_cast<HashTable_1410B0F00*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    Node_1410C17C0** ppBucket = &ppFirst[Hash_1410C17C0(tKey) & (nBuckets - 1)];
    Node_1410C17C0* pFound = *FindLink_1410C17C0(ppBucket, tKey);
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1410C17C0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_1410C17C0), 16);
        pFound = static_cast<Node_1410C17C0*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_00000001410B0F00(reinterpret_cast<HashTable_1410B0F00*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
