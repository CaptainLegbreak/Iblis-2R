struct Hash_1405BBDA0
{
    char unk0x00[0x18];
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

// The hash table's reserve(): rebuilds it with enough buckets for the given element count at its maximum load factor.
// 0x00000001405BBDA0
void sub_00000001405BBDA0(Hash_1405BBDA0* pHash, unsigned long long nCount)
{
    sub_0000000140086D30(pHash, static_cast<unsigned long long>(static_cast<float>(nCount) / pHash->fMaxLoadFactor + 0.5F));
}
