struct D2HashNode { D2HashNode* pNext; unsigned int nKey; int nValue; };
struct D2HashMap { unsigned long long nBucketCount; D2HashNode** pBuckets; char unknown[0x10]; };
struct D2HashGroups { D2HashMap maps[3]; };
// MurmurHash3 finalizer; its first shift is redundant for this zero-extended32-bit key.
inline unsigned long long MixKey(unsigned long long h) { h ^= h >> 33; h *= 0xFF51AFD7ED558CCDull; h ^= h >> 33; h *= 0xC4CEB9FE1A85EC53ull; h ^= h >> 33; return h; }
inline D2HashMap* SelectMap(D2HashGroups* pGroups, unsigned char nType)
{
    switch (nType) { case 0: return &pGroups->maps[0]; case 1: return &pGroups->maps[1]; case 2: return &pGroups->maps[2]; default: return nullptr; }
}
// 0x000000014029BE40
int* sub_000000014029BE40(D2HashGroups* pGroups, unsigned char nType, unsigned int nKey)
{
    D2HashMap* pMap = SelectMap(pGroups, nType);
    if (!pMap || !pMap->pBuckets) return nullptr;
    unsigned long long nIndex = MixKey(nKey) & (pMap->nBucketCount - 1);
    D2HashNode** ppNode = &pMap->pBuckets[nIndex];
    while (*ppNode && (*ppNode)->nKey != nKey) ppNode = &(*ppNode)->pNext;
    if (*ppNode) return &(*ppNode)->nValue;
    return nullptr;
}
