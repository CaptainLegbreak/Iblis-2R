// 0x00000001404062F0  the per-game record of a game: a lookup in the game-keyed hash map at 0x142A9C010
// (blz chained hash table: bucket count, buckets; nodes { next, key, value }, MurmurHash3's fmix64 on the key).
// mxl2012-d2r: "Process all games (timer entry, loops the 1024 game slots) | 0x406400, slots 0x2a9c020,
// 0x4062f0(id) = game".
// iblis: std:c++17
#include "D2Assert.h"

struct D2GameStrc;

struct D2GameMapNodeStrc
{
    D2GameMapNodeStrc* pNext;                        // +0x00
    D2GameStrc* pKey;                                // +0x08
    char tValue[0x8];                                // +0x10
};

struct D2GameMapStrc
{
    unsigned long long nBucketCount;                 // +0x00
    D2GameMapNodeStrc** ppBuckets;                   // +0x08
};

extern void* g_0000000142A9C010;   // 0x0000000142A9C010

__forceinline unsigned long long GameMapHash(unsigned long long nHash)
{
    nHash ^= nHash >> 33;
    nHash *= 0xFF51AFD7ED558CCD;
    nHash ^= nHash >> 33;
    nHash *= 0xC4CEB9FE1A85EC53;
    return nHash;
}

// 0x00000001404062F0
void* sub_00000001404062F0(D2GameStrc* pGame)
{
    D2GameMapStrc* pMap = static_cast<D2GameMapStrc*>(g_0000000142A9C010);
    if (!pMap || !pMap->ppBuckets)
    {
        return nullptr;
    }

    unsigned long long nHash = GameMapHash(reinterpret_cast<unsigned long long>(pGame));
    nHash ^= nHash >> 33;
#line 1120 "package_cache\\blz\\3.11.4\\include\\blz\\internal\\chained_hash_table.h"
    D2_ASSERT(pMap->ppBuckets);
    D2GameMapNodeStrc* pLink = reinterpret_cast<D2GameMapNodeStrc*>(&pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)]);
    for (D2GameMapNodeStrc* pNode = pLink->pNext; pNode && pGame != pNode->pKey; pNode = pNode->pNext)
    {
        pLink = pNode;
    }

    if (!pLink->pNext)
    {
        return nullptr;
    }
    return pLink->pNext->tValue;
}
