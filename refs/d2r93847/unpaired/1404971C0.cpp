#include "D2Assert.h"
struct D2UniqueModEntry;
struct D2UniqueModUsage { unsigned nSuccessfulUses; unsigned nCandidateCursor; };
struct D2UniqueModNode { D2UniqueModNode* pNext; const D2UniqueModEntry* pKey; D2UniqueModUsage tValue; };
struct D2UniqueModTable { unsigned long long nBuckets; D2UniqueModNode** ppBuckets; unsigned long long nSize; float fMaxLoad; };
void sub_000000014049B690(D2UniqueModTable*, unsigned long long); // 0x000000014049B690
bool MONSTERUNIQUE_GrowUsageTableIfNeeded(D2UniqueModTable*); // 0x000000014049B610
struct DamageAllocator;
struct DamageAllocatorVTable { void* pUnused; void* (*pfnAlloc)(DamageAllocator*, unsigned long long, unsigned long long); };
struct DamageAllocator { const DamageAllocatorVTable* pVTable; };
DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

// 0x00000001404971C0
D2UniqueModUsage* MONSTERUNIQUE_GetOrAddMinionUsage(D2UniqueModTable* pMap, const D2UniqueModEntry* const* ppKey)
{
    if (!pMap->ppBuckets)
        sub_000000014049B690(pMap, pMap->nBuckets);
    unsigned long long nHash = reinterpret_cast<unsigned long long>(*ppKey);
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
    D2_ASSERT(pMap->ppBuckets);
    D2UniqueModNode** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    D2UniqueModNode** ppNode = ppBucket;
    const D2UniqueModEntry* const& pKey = *ppKey;
    for (D2UniqueModNode* pNode = *ppBucket; pNode && pKey != pNode->pKey; pNode = pNode->pNext)
        ppNode = &pNode->pNext;
    D2UniqueModNode* pNode = *ppNode;
    if (!pNode)
    {
        DamageAllocator* pAllocator = FOG_GetAllocator();
        const auto pfnAlloc = pAllocator->pVTable->pfnAlloc;
        pNode = static_cast<D2UniqueModNode*>(pfnAlloc(pAllocator, sizeof(D2UniqueModNode), 16));
        pNode->pNext = *ppBucket;
        pNode->pKey = *ppKey;
        pNode->tValue = {};
        // The reference explicitly clears the cursor after initializing the usage pair.
        static_cast<volatile D2UniqueModUsage&>(pNode->tValue).nCandidateCursor = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        MONSTERUNIQUE_GrowUsageTableIfNeeded(pMap);
    }
    return &pNode->tValue;
}
