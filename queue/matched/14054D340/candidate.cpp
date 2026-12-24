struct IntHashTable_140510E10
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140077F70(IntHashTable_140510E10* pMap, unsigned long long nRequested);   // 0x0000000140510E10

// Doubles the bucket count when the hash table is above its maximum load factor; returns whether it rehashed.
// 0x000000014054D340
bool sub_000000014054D340(IntHashTable_140510E10* pHash)
{
    if (static_cast<float>(pHash->nSize) / static_cast<float>(pHash->nBuckets) > pHash->fMaxLoadFactor)
    {
        sub_0000000140077F70(pHash, pHash->nBuckets * 2);
        return true;
    }
    return false;
}
