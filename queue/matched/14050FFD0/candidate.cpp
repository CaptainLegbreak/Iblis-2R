struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Hash_14050FFD0
{
    unsigned long long nBuckets;            // 0x00
    char pad08[0x8];                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18
};

// Doubles the bucket count when the load factor goes over the limit; reports whether it did.
// 0x000000014050FFD0
bool sub_000000014050FFD0(Hash_14050FFD0* pHash)
{
    unsigned long long nBuckets = pHash->nBuckets;
    if ((float)pHash->nSize / (float)nBuckets > pHash->fMaxLoad)
    {
        sub_00000001400DD330((U64HashTable_1400DD330*)pHash, nBuckets * 2);
        return true;
    }
    return false;
}
