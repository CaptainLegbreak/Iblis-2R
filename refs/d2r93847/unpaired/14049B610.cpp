struct D2UniqueModEntry;
struct D2UniqueModUsage { unsigned nSuccessfulUses; unsigned nCandidateCursor; };
struct D2UniqueModNode { D2UniqueModNode* pNext; const D2UniqueModEntry* pKey; D2UniqueModUsage tValue; };
struct D2UniqueModTable { unsigned long long nBuckets; D2UniqueModNode** ppBuckets; unsigned long long nSize; float fMaxLoad; };
void sub_000000014049B690(D2UniqueModTable*, unsigned long long); // 0x000000014049B690
// 0x000000014049B610
bool MONSTERUNIQUE_GrowUsageTableIfNeeded(D2UniqueModTable* pMap)
{
    if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBuckets) > pMap->fMaxLoad)
    {
        sub_000000014049B690(pMap, pMap->nBuckets * 2);
        return true;
    }
    return false;
}
