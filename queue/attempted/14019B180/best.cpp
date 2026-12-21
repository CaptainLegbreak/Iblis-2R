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

struct BlzHashNode
{
    BlzHashNode* pNext;                              // +0x00
    unsigned int nKey;                                  // +0x08
};
struct BlzHashTable;

// A node of the global map: the chain link, the key and its value.
struct MapNode_14019B180
{
    MapNode_14019B180* pNext;   // 0x00
    unsigned int nKey;          // 0x08
    int nValue;                 // 0x0C
};

void sub_14019B3B0(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x14019B3B0

extern unsigned long long g_00000001419EB808;      // 0x00000001419EB808  bucket count
extern MapNode_14019B180** g_00000001419EB810;     // 0x00000001419EB810  buckets
extern unsigned long long g_00000001419EB818;      // 0x00000001419EB818  entry count
extern float g_00000001419EB820;                   // 0x00000001419EB820  maximum load factor

static __forceinline unsigned long long HashKey_14019B180(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// The global map's value for the key, added as 0 when missing.
// 0x000000014019B180
int* sub_000000014019B180(BlzHashTable* pThis, const unsigned int* pKey)
{
    if (!g_00000001419EB810)
        sub_14019B3B0(pThis, g_00000001419EB808);
    unsigned int nKey = *pKey;
    unsigned long long nIndex = HashKey_14019B180(nKey) & (g_00000001419EB808 - 1);
    MapNode_14019B180** ppBucket = &g_00000001419EB810[nIndex];
    MapNode_14019B180** ppLink = ppBucket;
    MapNode_14019B180* pFound = *ppLink;
    while (pFound)
    {
        if (nKey == pFound->nKey)
            break;
        ppLink = &pFound->pNext;
        pFound = *ppLink;
    }
    pFound = *ppLink;
    if (pFound)
        return &pFound->nValue;
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    MapNode_14019B180* pNode = static_cast<MapNode_14019B180*>(pAllocator->pVTable->pfAlloc(pAllocator, 0x10, 0x10));
    pNode->pNext = *ppBucket;
    pNode->nKey = *pKey;
    pNode->nValue = 0;
    *ppBucket = pNode;
    ++g_00000001419EB818;
    if ((float)g_00000001419EB818 / (float)g_00000001419EB808 > g_00000001419EB820)
        sub_14019B3B0(pThis, g_00000001419EB808 * 2);
    return &pNode->nValue;
}
