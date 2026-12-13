extern unsigned long long g_000000014199C838;   // 0x000000014199C838

struct Node_140C19B30
{
    Node_140C19B30* pNext;      // 0x00
    unsigned long long nKey;    // 0x08
    void* pValue;               // 0x10
};

struct Map_140C19B30
{
    char unk0x00[0x38];
    unsigned long long nBuckets;    // 0x38
    Node_140C19B30** ppBuckets;     // 0x40
};

inline unsigned long long Mix_140C19B30(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Finds the entry for the key in g_000000014199C838 (bucket = MurmurHash3 finaliser of the key, masked by the
// power-of-two bucket count) and returns its value; the entry is assumed present.
// 0x0000000140C19B30
void* sub_0000000140C19B30(const Map_140C19B30* pMap)
{
    unsigned long long nMask = pMap->nBuckets - 1;
    unsigned long long nKey = g_000000014199C838;
    unsigned long long nIndex = nMask & Mix_140C19B30(nKey);
    Node_140C19B30* pNode = pMap->ppBuckets[nIndex];
    for (;;)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
}
