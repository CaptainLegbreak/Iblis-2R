struct Set_140077F70
{
    char unk0x00[0x18];
    float fMaxLoadFactor;                   // 0x18
};

void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

// The hash table's reserve(): rebuilds it with enough buckets for the given element count at its maximum load factor.
// 0x000000014054D2D0
void sub_000000014054D2D0(Set_140077F70* pHash, unsigned long long nCount)
{
    sub_0000000140077F70(pHash, static_cast<unsigned long long>(static_cast<float>(nCount) / pHash->fMaxLoadFactor + 0.5F));
}
