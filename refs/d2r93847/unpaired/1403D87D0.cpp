// Finds a player entry by type (0..2 select the hash maps at +0x00, +0x20 and +0x40) and id: the map is a
// chained hash keyed by the id (murmur3 finalizer), the result points at the entry's value (+0x0C), or null.

#include "D2Assert.h"

struct D2PlayerEntryNodeStrc
{
    D2PlayerEntryNodeStrc* pNext;                    // +0x00
    unsigned int nId;                                // +0x08
    char tValue;                                     // +0x0C
};

__forceinline unsigned long long ChronicleHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

struct D2PlayerEntryMapStrc
{
    unsigned long long nBucketCount;                 // +0x00
    D2PlayerEntryNodeStrc** ppBuckets;               // +0x08
    char _unk0x10[0x10];

    __forceinline D2PlayerEntryNodeStrc* const* BucketFor(const unsigned int& nId) const
    {
        unsigned long long nHash = ChronicleHash(nId);
        nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
        D2_ASSERT(ppBuckets);
        return &ppBuckets[nHash & (nBucketCount - 1)];
    }

    D2PlayerEntryNodeStrc* Find(unsigned int nId) const
    {
        if (!ppBuckets)
        {
            return nullptr;
        }

        D2PlayerEntryNodeStrc* const* ppLink = BucketFor(nId);
        for (D2PlayerEntryNodeStrc* pNode = *ppLink; pNode && nId != pNode->nId; pNode = pNode->pNext)
        {
            ppLink = &pNode->pNext;
        }

        return *ppLink;
    }
};

struct D2PlayerEntryListStrc
{
    D2PlayerEntryMapStrc tMaps[3];                   // +0x00, +0x20, +0x40
};

static __forceinline D2PlayerEntryMapStrc* sub_00000001403D87D0_GetMap(D2PlayerEntryListStrc* pList, unsigned char nType)
{
    switch (nType)
    {
    case 0:
        return &pList->tMaps[0];
    case 1:
        return &pList->tMaps[1];
    case 2:
        return &pList->tMaps[2];
    }
    return nullptr;
}

// 0x00000001403D87D0
void* sub_00000001403D87D0(D2PlayerEntryListStrc* pList, unsigned char nType, int nId)
{
    D2PlayerEntryMapStrc* pMap = sub_00000001403D87D0_GetMap(pList, nType);
    if (!pMap)
    {
        return nullptr;
    }

    if (D2PlayerEntryNodeStrc* pNode = pMap->Find(nId))
    {
        return &pNode->tValue;
    }
    return nullptr;
}
