struct UIntHashTable_14007C1C0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140077F70(UIntHashTable_14007C1C0* pMap, unsigned long long nRequested);   // 0x0000000140086C30

// Doubles the bucket count when the hash table is above its maximum load factor; returns whether it rehashed.
// 0x0000000140087710
bool sub_0000000140087710(UIntHashTable_14007C1C0* pHash)
{
    if (static_cast<float>(pHash->nSize) / static_cast<float>(pHash->nBuckets) > pHash->fMaxLoadFactor)
    {
        sub_0000000140077F70(pHash, pHash->nBuckets * 2);
        return true;
    }
    return false;
}
