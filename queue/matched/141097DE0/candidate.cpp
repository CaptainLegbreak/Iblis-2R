namespace
{
// The verified map lookups, kept in this unit so the compiler knows which registers they leave alone, as LTCG did.
// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x20, or null.
struct Value_00000001410C1380
{
    char _unk00[0x20];
    char tMember;                           // 0x20
};

struct Node_00000001410C1380
{
    Node_00000001410C1380* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_00000001410C1380* pValue;         // 0x10
};

struct Map_00000001410C1380
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001410C1380** ppBuckets;      // 0x08
};

static inline Node_00000001410C1380** FindLink_00000001410C1380(const Map_00000001410C1380* pMap, Node_00000001410C1380** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_00000001410C1380** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_00000001410C1380* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x00000001410C1380
__declspec(noinline) void* sub_00000001410C1380(const Map_00000001410C1380* pMap, unsigned long long nKey)
{
    Node_00000001410C1380** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_00000001410C1380* pNode = *FindLink_00000001410C1380(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}

struct Node_0000000141094930
{
    Node_0000000141094930* pNext;   // 0x00
    unsigned long long nKey;        // 0x08
    void* pValue;                   // 0x10
};

struct HashMap_0000000141094930
{
    unsigned long long nBuckets;               // 0x00  a power of two
    Node_0000000141094930** ppBuckets;         // 0x08
};

inline unsigned long long Mix(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}

// Looks a key up in a chained hash map keyed by a 64-bit value; returns the stored value, or null.
// 0x0000000141094930
__declspec(noinline) void* sub_0000000141094930(HashMap_0000000141094930* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    Node_0000000141094930** ppLink = &pMap->ppBuckets[Mix(nKey) & (pMap->nBuckets - 1)];
    for (Node_0000000141094930* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_0000000141094930* pFound = *ppLink;
    return pFound ? pFound->pValue : nullptr;
}
}

struct Config_141097DE0
{
    char pad0x000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

struct Context_141097DE0
{
    void* pUnk00;
    Config_141097DE0* pConfig;              // 0x08
    unsigned long long* pKey;               // 0x10
    bool* pFound;                           // 0x18
};

// Clears the found flag unless the source maps the configured id to a set that holds the key.
// 0x0000000141097DE0
void sub_0000000141097DE0(Context_141097DE0* pThis, Map_00000001410C1380* pSource)
{
    HashMap_0000000141094930* pEntry = (HashMap_0000000141094930*)sub_00000001410C1380(pSource, pThis->pConfig->nId);
    if (pEntry == nullptr || sub_0000000141094930(pEntry, *pThis->pKey) == nullptr)
        *pThis->pFound = false;
}
