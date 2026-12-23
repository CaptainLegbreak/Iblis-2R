struct UIntHashTable_14057FA10
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140086D30(UIntHashTable_14057FA10* pMap, unsigned long long nRequested);   // 0x000000014057FA10

// Doubles the bucket count when the hash table is above its maximum load factor; returns whether it rehashed.
// 0x00000001405BBE90
bool sub_00000001405BBE90(UIntHashTable_14057FA10* pHash)
{
    if (static_cast<float>(pHash->nSize) / static_cast<float>(pHash->nBuckets) > pHash->fMaxLoadFactor)
    {
        sub_0000000140086D30(pHash, pHash->nBuckets * 2);
        return true;
    }
    return false;
}
