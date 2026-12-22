// Forgets a unit: removes its id (or -1 for no unit) from the id list, and for the three counted kinds
// (0x2E9 to 0x2EB) lowers the kind's positive count by one.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ShortHashNode_1403D3200
{
    ShortHashNode_1403D3200* pNext;                 // +0x00
    short nKey;                                     // +0x08
    int nValue;                                     // +0x0C
};

struct ShortHashTable_1403D3200
{
    unsigned long long nBucketCount;                // +0x00
    ShortHashNode_1403D3200** ppBuckets;            // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_00000001403D3200(ShortHashTable_1403D3200* pMap, unsigned long long nRequested);   // 0x00000001403D3200

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline bool RehashIfFull(ShortHashTable_1403D3200* pMap)
{
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
    {
        sub_00000001403D3200(pMap, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}

inline ShortHashNode_1403D3200** FindLink(ShortHashNode_1403D3200** ppLink, short nKey)
{
    ShortHashNode_1403D3200* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

inline ShortHashNode_1403D3200* GetNode(ShortHashTable_1403D3200* pMap, const short* pKey)
{
    if (!pMap->ppBuckets)
        sub_00000001403D3200(pMap, pMap->nBucketCount);
    ShortHashNode_1403D3200** ppBucket = &pMap->ppBuckets[HashKey(*pKey) & (pMap->nBucketCount - 1)];
    ShortHashNode_1403D3200** ppLink = FindLink(ppBucket, *pKey);
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        ShortHashNode_1403D3200* pNode = static_cast<ShortHashNode_1403D3200*>(pfAlloc(pAllocator, sizeof(ShortHashNode_1403D3200), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = *pKey;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        RehashIfFull(pMap);
        return pNode;
    }
    return *ppLink;
}

int* sub_00000001403D3080(ShortHashTable_1403D3200* pMap, const short* pKey);   // 0x00000001403D3080

struct IdList_1403D0470
{
    int* pData;                                     // +0x00
    unsigned long long nSize;                       // +0x08

    void Erase(int* pFirst, int* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = (pData + nSize) - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(int));
            nSize = (pFirst + nTail) - pData;
        }
    }
};

inline int* Remove_1403D0470(int* pFirst, int* pLast, int nValue)
{
    while (pFirst != pLast && *pFirst != nValue)
        ++pFirst;
    int* pOut = pFirst;
    for (int* p = pFirst; p != pLast; ++p)
    {
        if (*p != nValue)
            *pOut++ = *p;
    }
    return pOut;
}

struct UnitRef_1403D0470
{
    char pad0x00[8];
    int nId;                                        // +0x08
};

struct Tracker_1403D0470
{
    char pad0x00000[0x18FE8];
    IdList_1403D0470 tIds;                          // +0x18FE8
    char pad0x18FF8[0x10];
    ShortHashTable_1403D3200 tCounts;               // +0x19008

    int OnRemove(void* pUnused, UnitRef_1403D0470* pUnit, void* pUnused2, void* pUnused3, unsigned short nKind);
};

// 0x00000001403D0470
int Tracker_1403D0470::OnRemove(void* pUnused, UnitRef_1403D0470* pUnit, void* pUnused2, void* pUnused3, unsigned short nKind)
{
    const int nId = pUnit != nullptr ? pUnit->nId : -1;
    int* pEnd = tIds.pData + tIds.nSize;
    int* pFirst = Remove_1403D0470(tIds.pData, pEnd, nId);
    tIds.Erase(pFirst, pEnd);
    if ((unsigned short)(nKind - 0x2E9) <= 2 && *sub_00000001403D3080(&tCounts, (short*)&nKind) > 0)
        --*sub_00000001403D3080(&tCounts, (short*)&nKind);
    return 0;
}
