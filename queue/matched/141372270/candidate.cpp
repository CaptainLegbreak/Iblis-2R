struct U64HashTable_14134A150
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140086D30(U64HashTable_14134A150* pMap, unsigned long long nRequested);   // 0x000000014134A150

// Doubles the bucket count when the hash table is above its maximum load factor; returns whether it rehashed.
// 0x0000000141372270
bool sub_0000000141372270(U64HashTable_14134A150* pHash)
{
    if (static_cast<float>(pHash->nSize) / static_cast<float>(pHash->nBuckets) > pHash->fMaxLoadFactor)
    {
        sub_0000000140086D30(pHash, pHash->nBuckets * 2);
        return true;
    }
    return false;
}
