struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001400DCEF0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400DCEF0
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

inline bool GetFlag_14015F370(unsigned long long nKey)
{
    return sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0, nKey);
}

// Sets the trade screen's two flags, with the sound for one being set or for either being cleared.
// 0x000000014015F370
void sub_000000014015F370(bool bFirst, bool bSecond)
{
    const unsigned long long nFirstKey = 0x09B5174D9DE80534ull;
    const unsigned long long nSecondKey = 0x26DE2837DF8BADC2ull;
    if ((GetFlag_14015F370(nFirstKey) || GetFlag_14015F370(nSecondKey)) && (!bFirst || !bSecond))
        sub_00000001400F0180(3, nullptr, nullptr, nullptr, false);
    else if ((!GetFlag_14015F370(nFirstKey) && bFirst) || (bSecond && !GetFlag_14015F370(nSecondKey)))
        sub_00000001400F0180(1, nullptr, nullptr, nullptr, false);
    sub_00000001400DCEF0(g_0000000141E076B0, nFirstKey, &bFirst);
    sub_00000001400DCEF0(g_0000000141E076B0, nSecondKey, &bSecond);
}
