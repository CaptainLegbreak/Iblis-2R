#include <new>
struct Node_14050D610;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    Node_14050D610** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_14054D2D0 declaration is same prefix viewed by grow helper.
bool sub_0000000140087690(BlzIntHashTable*);   // 0x140087690
// iblis: differs Same table prefix as canonical Hash_14054D2D0 view; actual rehash template uses BlzIntHashTable.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Item_14050D610
{
    unsigned long long a[2];
};

// A vector of 16-byte items with room for 10 of its own (bit 63 of the capacity set while it uses that buffer).
struct ItemVector_14050D610
{
    Item_14050D610* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    Item_14050D610 aBuffer[10];                 // 0x18

    ItemVector_14050D610()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Aull)
    {
    }
};

struct Node_14050D610
{
    Node_14050D610* pNext;                      // 0x00
    int nKey;                                   // 0x08
    ItemVector_14050D610 tValue;                // 0x10
};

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

inline Node_14050D610** FindLink(Node_14050D610** link, int key)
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

inline Node_14050D610* GetNode(BlzIntHashTable* map, const int* key)
{
    if (!map->ppBuckets)
        sub_0000000140086A40_Rehash(map, map->nBucketCount);
    auto bucket = &map->ppBuckets[Hash(*key) & (map->nBucketCount - 1)];
    auto link = FindLink(bucket, *key);
    if (!*link)
    {
        auto allocator = sub_0000000140B3AC60();
        auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
        auto node = static_cast<Node_14050D610*>(allocate(allocator, sizeof(Node_14050D610), 16));
        node->pNext = *bucket;
        node->nKey = *key;
        new (&node->tValue) ItemVector_14050D610();
        *bucket = node;
        ++map->nSize;
        sub_0000000140087690(map);
        return node;
    }
    return *link;
}

// The vector stored under the key, inserted empty when missing.
// 0x000000014050D610
ItemVector_14050D610* sub_000000014050D610(BlzIntHashTable* map, const int* key)
{
    return &GetNode(map, key)->tValue;
}
