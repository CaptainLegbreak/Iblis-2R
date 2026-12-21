#include <new>
struct Node_140912E60;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    Node_140912E60** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_1405BBDA0 declaration is same prefix viewed by grow helper.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Value_140912E60
{
    void* p00;                                  // 0x00
    int n08;                                    // 0x08
    short w0C;                                  // 0x0C
    short w0E;                                  // 0x0E
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20

    Value_140912E60()
    {
        memset(this, 0, sizeof(*this));
        p00 = nullptr;
        w0C = 0;
        n10 = 0;
        p18 = nullptr;
        p20 = nullptr;
    }
};

struct Node_140912E60
{
    Node_140912E60* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Value_140912E60 tValue;                // 0x10
};
static_assert(sizeof(Node_140912E60) == 56, "node size");

inline unsigned long long Hash(const int& key)
{
    unsigned long long x = static_cast<long long>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140912E60** FindLink(Node_140912E60** link, int key)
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

inline Node_140912E60* GetNode(BlzIntHashTable* map, const int* key)
{
    if (!map->ppBuckets)
        sub_0000000140097090_Rehash(map, map->nBucketCount);
    auto bucket = &map->ppBuckets[Hash(*key) & (map->nBucketCount - 1)];
    auto link = FindLink(bucket, *key);
    if (!*link)
    {
        auto allocator = sub_0000000140BB4BD0();
        auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
        auto node = static_cast<Node_140912E60*>(allocate(allocator, sizeof(Node_140912E60), 16));
        node->pNext = *bucket;
        node->nKey = *key;
        new (&node->tValue) Value_140912E60();
        *bucket = node;
        ++map->nSize;
        if ((float)map->nSize / (float)map->nBucketCount > map->fMaxLoadFactor)
            sub_0000000140097090_Rehash(map, map->nBucketCount * 2);
        return node;
    }
    return *link;
}

// The value stored under the key, inserted value-initialised when missing (blz hash map of ints, operator[]).
// 0x0000000140912E60
Value_140912E60* sub_0000000140912E60(BlzIntHashTable* map, const int* key)
{
    return &GetNode(map, key)->tValue;
}
