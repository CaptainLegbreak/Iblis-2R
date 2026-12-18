#include "D2Assert.h"

// MonsterUnique.cpp's map of signed modifier weights. The insertion follows the same
// chained-map implementation that the Colossal use counters share.
struct D2VerifyMessageSite { D2AssertSite tSite; const char* szDetails; };
bool D2_ReportAssertMessage(D2AssertSite*, const char*, ...); // 0x0000000140078E50

using Size = unsigned long long;
struct D2DataTables { unsigned char pad0[0x1450]; Size nModifierRows; };
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

struct DamageAllocator;
struct DamageAllocatorVTable { void (*pReserved)(); void* (*pfAlloc)(DamageAllocator*, Size, Size); };
struct DamageAllocator { const DamageAllocatorVTable* pVTable; };
DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct D2MonsterModifierNode { D2MonsterModifierNode* pNext; int nId; int nWeight; };
struct D2MonsterModifierMap;
void MONSTERUNIQUE_RehashModifierWeights(D2MonsterModifierMap*, Size); // 0x000000014049B8A0

struct D2MonsterModifierMap {
    Size nBucketCount;
    D2MonsterModifierNode** ppBuckets;
    Size nSize;
    float fMaxLoadFactor;

    __forceinline int& operator[](const int& nId)
    {
        if (!ppBuckets)
            MONSTERUNIQUE_RehashModifierWeights(this, nBucketCount);
        Size nHash = static_cast<Size>(static_cast<long long>(nId));
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        D2MonsterModifierNode** ppBucket = &ppBuckets[(nBucketCount-1) & nHash];
        D2MonsterModifierNode** ppLink = ppBucket;
        for (D2MonsterModifierNode* pNode = *ppBucket; pNode && nId != pNode->nId; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        D2MonsterModifierNode* pNode = *ppLink;
        if (!pNode) {
            DamageAllocator* pAlloc = FOG_GetAllocator();
            auto pfAlloc = pAlloc->pVTable->pfAlloc;
            pNode = static_cast<D2MonsterModifierNode*>(pfAlloc(pAlloc, sizeof(D2MonsterModifierNode), sizeof(D2MonsterModifierNode)));
            pNode->pNext = *ppBucket;
            pNode->nId = nId;
            pNode->nWeight = 0;
            *ppBucket = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                MONSTERUNIQUE_RehashModifierWeights(this, nBucketCount * 2);
        }
        return pNode->nWeight;
    }
};
struct D2MonsterModifierEntry { int nId; int nAmount; int nMode; };

static __forceinline int CheckedRowCount(Size nRows)
{
    const int nCount = static_cast<int>(nRows);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<Size>(nCount) == nRows && nCount >= 0);
    return nCount;
}
// 0x000000014049BB30
void MONSTERUNIQUE_ApplyDesecratedUniqueModBoost(unsigned char nDataSet, const D2MonsterModifierEntry* pEntry, D2MonsterModifierMap* pMap)
{
    if (pEntry->nId < 0 || pEntry->nId >= CheckedRowCount(DATATBLS_GetDataTables(nDataSet)->nModifierRows))
    {
        if ([](...) -> bool {
            static D2VerifyMessageSite site = {
#line 364 "D2Game\\src\\Monster\\MonsterUnique.cpp"
                {__FILE__, __LINE__, "\"Invalid desecrated unique mod boost index.\"", "Verification Failed"},
                "BC_VERIFY: boost.uniqueMod >= UNIQUEMOD_NONE && boost.uniqueMod < DataTablesGetMonsterUniqueCount(ver)"
            };
            return D2_ReportAssertMessage(&site.tSite, "Invalid desecrated unique mod boost index.");
        }())
            __debugbreak();
        return;
    }
    int& nWeight = (*pMap)[pEntry->nId];
    switch (pEntry->nMode) {
    case 0:
        if (nWeight == 0x7fffffff || nWeight == (-0x7fffffff - 1))
            nWeight = pEntry->nAmount;
        else
            nWeight += pEntry->nAmount;
        break;
    case 1:
        nWeight = 0x7fffffff;
        break;
    case 2:
        nWeight = (-0x7fffffff - 1);
        break;
    }
}
