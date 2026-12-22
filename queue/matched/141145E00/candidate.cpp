#include <new>
#include <string.h>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_141145E00
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct HashTable_141135540;
void sub_0000000141135540(HashTable_141135540* pMap, unsigned long long nRequested);   // 0x0000000141135540

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
#pragma pack(push, 4)
// A generated message, seen through its fields: the copy constructor clears them and merges the source in.
struct Message_0000000141175800
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    void* p14;                                  // 0x14  two fields cleared together
    int n1C;                                    // 0x1C

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800

    Message_0000000141175800(const Message_0000000141175800& from)
    {
        pVtbl = g_00000001417CBD98;
        p08 = nullptr;
        p14 = nullptr;
        memset(&n10, 0, sizeof(n10));
        MergeFrom(from);
    }
    unsigned int GetId() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18); }
};
#pragma pack(pop)
inline unsigned long long Mix_141145E00(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline void Combine_141145E00(unsigned long long& nSeed, unsigned int n)
{
    nSeed ^= Mix_141145E00(n) + 0x9e3779b9u + (nSeed << 6) + (nSeed >> 2);
}

inline unsigned long long Hash_141145E00(const Message_0000000141175800& tKey)
{
    unsigned long long nSeed = 0;
    Combine_141145E00(nSeed, tKey.GetId());
    return nSeed;
}

struct Node_141145E00;
inline Node_141145E00** FindLink_141145E00(Node_141145E00** ppLink, const Message_0000000141175800& tKey);

// The value: two pointers and a count, all empty at first.
struct Value_141145E00
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10

    Value_141145E00() : p00(nullptr), p08(nullptr), n10(0) {}
};

struct Pair_141145E00
{
    alignas(8) Message_0000000141175800 tKey;
    Value_141145E00 tValue;

    __forceinline void CopyFrom(const Message_0000000141175800& t)
    {
        ::new (static_cast<void*>(&tKey)) Message_0000000141175800(t);
        ::new (static_cast<void*>(&tValue)) Value_141145E00();
    }
};
struct Node_141145E00
{
    Node_141145E00* pNext;                             // 0x00
    Pair_141145E00 tPair;                              // 0x08
};

inline Node_141145E00** FindLink_141145E00(Node_141145E00** ppLink, const Message_0000000141175800& tKey)
{
    Node_141145E00* pNode = *ppLink;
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
struct Map_141145E00
{
    unsigned long long nBuckets;                // 0x00
    Node_141145E00** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_141145E00& operator[](const Message_0000000141175800& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x0000000141145E00
Value_141145E00& Map_141145E00::operator[](const Message_0000000141175800& tKey)
{
    Node_141145E00** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000141135540(reinterpret_cast<HashTable_141135540*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    Node_141145E00** ppBucket = &ppFirst[Hash_141145E00(tKey) & (nBuckets - 1)];
    Node_141145E00* pFound = *FindLink_141145E00(ppBucket, tKey);
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_141145E00**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_141145E00), 16);
        pFound = static_cast<Node_141145E00*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000141135540(reinterpret_cast<HashTable_141135540*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
