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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

extern char g_0000000141A89070[];   // 0x0000000141A89070

// Rehashes the global int map at 0x141A89070; the map argument is unused.
// 0x00000001406D6340
static __declspec(noinline) void sub_00000001406D6340(BlzIntHashTable* pUnused, unsigned long long nRequested)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>(g_0000000141A89070);
    // BC_ASSERT(requested <= max_bucket_count()): compiled out of the retail build

    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    if (nMinimum < nRequested)
        nMinimum = nRequested;

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    BlzIntHashNode** ppNewBuckets = static_cast<BlzIntHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzIntHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzIntHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                BlzIntHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                BlzIntHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    BlzIntHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_00000001415B91B0();   // 0x00000001415B91B0

// A map node: int key and the icon path.
struct IconNode_14003A100
{
    IconNode_14003A100* pNext;          // 0x00
    int nKey;                           // 0x08
    const char* szPath;                 // 0x10
};

struct IconPair_14003A100
{
    int nKey;                           // 0x00
    const char* szPath;                 // 0x08
};

struct IconMap_14003A100
{
    unsigned long long nBucketCount;    // 0x00
    IconNode_14003A100** ppBuckets;     // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

// Dynamic initializer: registers the battery icon (0xE080) in the global icon map, then queues the map's teardown.
// 0x000000014003A100
void sub_000000014003A100()
{
    IconPair_14003A100 tPair = { 0xE080, "Handheld/Icon_Battery" };
    sub_00000001406D6340(nullptr, 8);
    IconMap_14003A100* pMap = reinterpret_cast<IconMap_14003A100*>(g_0000000141A89070);
    IconNode_14003A100** ppSlot = &pMap->ppBuckets[HashKey(tPair.nKey) & (pMap->nBucketCount - 1)];
    for (IconNode_14003A100* pNode = *ppSlot; pNode && pNode->nKey != tPair.nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    if (!*ppSlot)
    {
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
        IconNode_14003A100* pNew = static_cast<IconNode_14003A100*>(pAllocator->pVTable->pfAlloc(pAllocator, sizeof(IconNode_14003A100), 8));
        pNew->pNext = nullptr;
        *(IconPair_14003A100*)&pNew->nKey = tPair;
        *ppSlot = pNew;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_00000001406D6340(nullptr, pMap->nBucketCount * 2);
    }
    atexit(sub_00000001415B91B0);
}
