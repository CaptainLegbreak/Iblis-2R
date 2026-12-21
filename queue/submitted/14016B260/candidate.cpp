struct Node_140167010
{
    Node_140167010* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140167010
{
    unsigned long long nBuckets;                // 0x00
    Node_140167010** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140167010* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140167010** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Inner_14016E920
{
    int nValue;                                      // +0x00
};

struct Value_14016E920
{
    char _unk0x00[0x10];
    Inner_14016E920* pInner;                         // +0x10
};

struct Node_14016E920
{
    Node_14016E920* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_14016E920* pValue;                         // +0x10
};

struct HashMap_14016E920
{
    unsigned long long nBuckets;                     // +0x00
    Node_14016E920** ppBuckets;                      // +0x08
};

namespace
{
// 0x0000000140167010
__declspec(noinline) bool sub_0000000140167010_impl(const Set_140167010* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

// 0x000000014016E920
__declspec(noinline) int sub_000000014016E920_impl(HashMap_14016E920* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_14016E920** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_14016E920* pNode = *ppLink; pNode; pNode = pNode->pNext)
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

inline bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey) { return sub_0000000140167010_impl(pSet, nKey); }
inline int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey) { return sub_000000014016E920_impl(pMap, nKey); }

struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
bool sub_000000014016CA80(int id);   // 0x000000014016CA80
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// Gives the unit stored under this key, or the default one when the key is absent.
// 0x000000014016B260
Unit* sub_000000014016B260()
{
    void* pTable = g_0000000141EF6918;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    if (sub_0000000140167010((const Set_140167010*)pTable, nKey))
    {
        int nId = sub_000000014016E920((HashMap_14016E920*)pTable, nKey);
        if (!sub_000000014016CA80(nId))
        {
            return sub_000000014006DD30(nId, 0);
        }
        return 0;
    }
    return sub_0000000140073B10(g_PlayerIndex);
}
