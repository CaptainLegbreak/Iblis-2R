// Blizzard chained hash map: finds the value for a signed 16-bit key, adding a zeroed one when it is missing.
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

// 0x00000001403D3080
int* sub_00000001403D3080(ShortHashTable_1403D3200* pMap, const short* pKey)
{
    return &GetNode(pMap, pKey)->nValue;
}
