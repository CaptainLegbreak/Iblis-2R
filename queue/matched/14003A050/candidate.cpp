// iblis: std:c++17
#include <new>
using Size = unsigned long long;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    int nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern BlzIntHashTable g_0000000141999E70;   // 0x0000000141999E70

void sub_0000000140666710(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140666710
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_000000014152AA40();   // 0x000000014152AA40

// A map node: int key and the icon path.
struct IconNode_14003A050
{
    IconNode_14003A050* pNext;          // 0x00
    int nKey;                           // 0x08
    const char* szPath;                 // 0x10
};

struct IconPair_14003A050
{
    IconPair_14003A050(int nKeyIn, const char* szIn) : nKey(nKeyIn), szPath(szIn) {}
    IconPair_14003A050(const IconPair_14003A050&) = default;
    int nKey;                           // 0x00
    const char* szPath;                 // 0x08
};

struct IconMap_14003A050
{
    unsigned long long nBucketCount;    // 0x00
    IconNode_14003A050** ppBuckets;     // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

inline void Insert_14003A050(IconMap_14003A050* pMap, const IconPair_14003A050& tPair, unsigned long long nHash)
{
    IconNode_14003A050** ppSlot = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    for (IconNode_14003A050* pNode = *ppSlot; pNode && tPair.nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    if (!*ppSlot)
    {
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
        IconNode_14003A050* pNew = static_cast<IconNode_14003A050*>(pAllocator->pVTable->pfAlloc(pAllocator, sizeof(IconNode_14003A050), 16));
        pNew->pNext = nullptr;
        new (&pNew->nKey) IconPair_14003A050(tPair);
        *ppSlot = pNew;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140666710(nullptr, pMap->nBucketCount * 2);
    }
}

inline void Emplace_14003A050(IconMap_14003A050* pMap, int nKey, const char* szPath)
{
    const unsigned long long nHash = HashKey(nKey);
    const IconPair_14003A050 tPair(nKey, szPath);
    // The range of pairs the map starts with: one.
    const IconPair_14003A050* const apPairs[2] = { &tPair, &tPair + 1 };
    sub_0000000140666710(nullptr, 8);
    Insert_14003A050(pMap, *apPairs[0], nHash);
}

// Dynamic initializer: registers the battery icon (0xE080) in the global icon map, then queues the map's teardown.
// 0x000000014003A050
void sub_000000014003A050()
{
    Emplace_14003A050(reinterpret_cast<IconMap_14003A050*>(&g_0000000141999E70), 0xE080, "Handheld/Icon_Battery");
    atexit(sub_000000014152AA40);
}
