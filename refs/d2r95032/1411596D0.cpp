struct UIntHashTable_14008B260
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280

// Doubles the bucket count when the hash table is above its maximum load factor; returns whether it rehashed.
// 0x00000001411596D0
bool sub_00000001411596D0(UIntHashTable_14008B260* pHash)
{
    if (static_cast<float>(pHash->nSize) / static_cast<float>(pHash->nBuckets) > pHash->fMaxLoadFactor)
    {
        sub_0000000140097280(pHash, pHash->nBuckets * 2);
        return true;
    }
    return false;
}
