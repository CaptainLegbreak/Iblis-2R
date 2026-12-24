struct Node_140138B30
{
    Node_140138B30* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140138B30
{
    unsigned long long nBuckets;                // 0x00
    Node_140138B30** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Inner_1401406C0
{
    int nValue;                                      // +0x00
};

struct Value_1401406C0
{
    char _unk0x00[0x10];
    Inner_1401406C0* pInner;                         // +0x10
};

struct Node_1401406C0
{
    Node_1401406C0* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_1401406C0* pValue;                         // +0x10
};

struct HashMap_1401406C0
{
    unsigned long long nBuckets;                     // +0x00
    Node_1401406C0** ppBuckets;                      // +0x08
};

namespace
{
// 0x0000000140138B30
__declspec(noinline) bool sub_0000000140138B30_impl(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

// 0x00000001401406C0
__declspec(noinline) int sub_00000001401406C0_impl(HashMap_1401406C0* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_1401406C0** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_1401406C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }

    if (!*ppLink)
        return 0;
    return (*ppLink)->pValue->pInner->nValue;
}
}

inline bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey) { return sub_0000000140138B30_impl(pSet, nKey); }
inline int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey) { return sub_00000001401406C0_impl(pMap, nKey); }

struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
bool sub_000000014013E940(int id);   // 0x000000014013E940
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_PlayerIndex;   // 0x0000000141DD2314

// Gives the unit stored under this key, or the default one when the key is absent.
// 0x000000014013CE60
Unit* sub_000000014013CE60()
{
    void* pTable = g_0000000141E076B0;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    if (sub_0000000140138B30((const Set_140138B30*)pTable, nKey))
    {
        int nId = sub_00000001401406C0((HashMap_1401406C0*)pTable, nKey);
        if (!sub_000000014013E940(nId))
        {
            return CLIENT_FindUnit(nId, 0);
        }
        return 0;
    }
    return sub_000000014006B290(g_PlayerIndex);
}
